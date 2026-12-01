#include "RunSql.h"
#include "sqlite.h"
#include "sqlitedb.h"
#include "Data.h"

#include <chrono>
#include <QApplication>
#include <QMessageBox>
#include <QRegularExpression>

RunSql::RunSql(DBBrowserDB& _db, QString query, int execute_from_position, int _execute_to_position, bool _interrupt_after_statements) :
    db(_db),
    may_continue_with_execution(true),
    interrupt_after_statements(_interrupt_after_statements),
    execute_current_position(execute_from_position),
    execute_to_position(_execute_to_position),
    structure_updated(false),
    savepoint_created(false),
    was_dirty(db.getDirty()),
    modified(false)
{
    // Get lock to set up everything
    std::unique_lock<std::mutex> lk(m);

    // Cancel if there is nothing to execute. Note that the positions are byte positions in the UTF-8 encoded query and not character positions,
    // so we can't use them with QString::mid() because they differ as soon as there are multibyte characters in front of the part to execute.
    const QString query_to_execute = QString::fromUtf8(query.toUtf8().mid(execute_from_position, execute_to_position-execute_from_position)).trimmed();
    if(query.trimmed().isEmpty() || query.trimmed() == ";" || execute_from_position == execute_to_position ||
            query_to_execute.isEmpty() || query_to_execute == ";")
        return;

    // All replacements in the query should be made by the same amount of characters, so the positions in the file
    // for error indicators and line and column logs are not displaced.
    // Whitespace and comments are discarded by SQLite, so it is better to just let it ignore them.
    query = query.replace(QRegularExpression("^(\\s*)BEGIN TRANSACTION;", QRegularExpression::CaseInsensitiveOption), "\\1                  ");
    query = query.replace(QRegularExpression("COMMIT;(\\s*)$", QRegularExpression::CaseInsensitiveOption), "       \\1");

    // Convert query to byte array which we will use from now on, starting from the determined start position and
    // until the end of the SQL code. By doing so we go further than the determined end position because in Line
    // mode the last statement might go beyond that point.
    queries_left_to_execute = query.toUtf8().mid(execute_from_position);
}

void RunSql::run()
{
    // Execute statement by statement
    for(;;)
    {
        if(!executeNextStatement())
            break;
    }

    // Execution finished

    // If the DB structure was changed by some command in this SQL script, send a signal
    if(structure_updated)
        emit structureUpdated();
}

void RunSql::startNextStatement()
{
    std::unique_lock<std::mutex> lk(m);
    may_continue_with_execution = true;
    cv.notify_one();
}

void RunSql::stop()
{
    std::unique_lock<std::mutex> lk(m);

    stopExecution();
    if(pDb)
        sqlite3_interrupt(pDb.get());
    may_continue_with_execution = true;
    cv.notify_all();
}

bool RunSql::executeNextStatement()
{
    std::unique_lock<std::mutex> lk(m);

    // Is there anything left to do?
    if(queries_left_to_execute.isEmpty())
        return false;

    // SQLite skips white space, comments and empty statements in front of a statement. So if there is nothing else left in the part we want to
    // execute, the statement SQLite would find next belongs to a later part (e.g. the following line when executing the current line) and
    // must not be executed.
    if(execute_current_position + findStatementStart(queries_left_to_execute) >= execute_to_position)
    {
        stopExecution();
        return false;
    }

    // Start execution timer
    auto time_start = std::chrono::high_resolution_clock::now();

    // Prepare next statement
    const char* tail = queries_left_to_execute.data();
    int tail_length = queries_left_to_execute.length();
    const char* qbegin = tail;
    acquireDbAccess();
    sqlite3_stmt* vm;
    int sql3status = sqlite3_prepare_v2(pDb.get(), tail, tail_length, &vm, &tail);
    QString executed_query = QString::fromUtf8(qbegin, static_cast<int>(tail - qbegin)).trimmed();
    int tail_length_before = tail_length;
    tail_length -= static_cast<int>(tail - qbegin);
    int end_of_current_statement_position = execute_current_position + tail_length_before - tail_length;
    queries_left_to_execute = QByteArray(tail);     // Save remaining statements
    lk.unlock();

    // Measure time up until here. We do that to not include the time spent on opening any message boxes or creating savepoints
    // because both are not part of the actual query execution.
    auto time_end_prepare = std::chrono::high_resolution_clock::now();
    auto time_for_prepare_in_ms = std::chrono::duration_cast<std::chrono::milliseconds>(time_end_prepare - time_start);

    // If there was no actual statement (e.g. empty line or comments), SQLite returns SQLITE_OK but vm is nullptr.
    // We can safely skip execution of this block.
    if (sql3status == SQLITE_OK && !vm)
    {
        lk.lock();
        releaseDbAccess();

        execute_current_position = end_of_current_statement_position;
        if(execute_current_position >= execute_to_position)
        {
            stopExecution();
            return false;
        }
        return true;
    }

    // Execute prepared statement
    QString error;
    if (sql3status == SQLITE_OK)
    {
        // What type of query was this?
        StatementType query_type = getQueryType(executed_query);

        // Check whether the DB structure will be changed by actually running this statement
        if(!structure_updated && (query_type == AlterStatement ||
                                  query_type == CreateStatement ||
                                  query_type == DropStatement ||
                                  query_type == RollbackStatement ||
                                  query_type == AttachStatement ||
                                  query_type == DetachStatement ||
                                  query_type == AnalyzeStatement))
            structure_updated = true;

        // Check whether this is trying to set a pragma or to vacuum the database
        if((query_type == PragmaStatement && executed_query.contains('=') && !executed_query.contains("defer_foreign_keys", Qt::CaseInsensitive)) || query_type == VacuumStatement)
        {
            // We're trying to set a pragma. If the database has been modified it needs to be committed first. We'll need to ask the
            // user about that
            if(db.getDirty())
            {
                // Ask user, then check if we should abort execution or continue with it. We depend on a BlockingQueueConnection here which makes sure to
                // block this worker thread until the slot function in the main thread is completed and could tell us about its decision.
                emit confirmSaveBeforePragmaOrVacuum();
                // We know user's answer because stopExecution will set execution_to_position to 0
                if(execute_to_position > 0)
                {
                    releaseDbAccess();
                    // Commit all changes
                    db.releaseAllSavepoints();
                    acquireDbAccess();
                    savepoint_created = false;
                } else {
                    // Abort
                    emit statementErrored(tr("Execution aborted by user"), execute_current_position, execute_current_position + (query_type == PragmaStatement ? 5 : 6));
                    releaseDbAccess();
                    return false;
                }
            }
        } else {
            // We're not trying to set a pragma or to vacuum the database. In this case make sure a savepoint has been created in order to avoid committing
            // all changes to the database immediately. Don't set more than one savepoint.

            if(!savepoint_created && !db.readOnly())
            {
                // We have to start a transaction before we create the prepared statement otherwise every executed
                // statement will get committed after the prepared statement gets finalized
                releaseDbAccess();
                // Allow later undoing of this single execution with a non-unique savepoint.
                db.setUndoSavepoint();
                // And set the unique savepoint (if not already set) for the full current transaction.
                db.setSavepoint();
                acquireDbAccess();
                savepoint_created = true;
            }
        }

        // Start measuring time from here again
        time_start = std::chrono::high_resolution_clock::now();

        if(sql3status == SQLITE_OK || sql3status == SQLITE_ROW) {
            // Check if this statement returned any data. We skip this check if this is an ALTER TABLE statement which, for some reason, are reported to return one column.
            if(query_type != AlterStatement && sqlite3_column_count(vm))
            {
                // It did. So it is definitely some SELECT statement or similar and we don't need to actually execute it here
                sql3status = SQLITE_ROW;
            } else {
                // It did not. So it's probably some modifying SQL statement and we want to execute it here. If for some reason
                // it turns out to return data after all, we just change the status
                sql3status = sqlite3_step(vm);

                // SQLite returns SQLITE_DONE when a valid SELECT statement was executed but returned no results. To run into the branch that updates
                // the status message and the table view anyway manipulate the status value here. This is also done for PRAGMA statements as they (sometimes)
                // return rows just like SELECT statements, too.
                if((query_type == SelectStatement || query_type == PragmaStatement) && sql3status == SQLITE_DONE)
                    sql3status = SQLITE_ROW;
          }
        }
        const bool stmt_readonly = sqlite3_stmt_readonly(vm) != 0;

        // Destroy statement
        sqlite3_finalize(vm);

        switch(sql3status)
        {
        case SQLITE_ROW:
        {
            // If we get here, the SQL statement returns some sort of data. So hand it over to the model for display. Don't set the modified flag
            // because statements that display data don't change data as well, except if the statement are one of INSERT/UPDATE/DELETE that could
            // return data with the RETURNING keyword.

            releaseDbAccess();

            lk.lock();

            // Set the modified flag to true if the statement was one of INSERT/UPDATE/DELETE triggered by a possible RETURNING keyword,
            // or any other non-readonly statement such as WITH ... INSERT ... RETURNING.
            if (query_type == InsertStatement || query_type == UpdateStatement || query_type == DeleteStatement || !stmt_readonly)
                modified = true;

            may_continue_with_execution = false;

            auto time_end = std::chrono::high_resolution_clock::now();
            auto time_in_ms = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start) + time_for_prepare_in_ms;
            emit statementReturnsRows(executed_query, execute_current_position, end_of_current_statement_position, time_in_ms.count());

            // Make sure the next statement isn't executed until we're told to do so
            if(interrupt_after_statements)
                cv.wait(lk, [this](){ return may_continue_with_execution; });
            lk.unlock();
            break;
        }
        case SQLITE_DONE:
        case SQLITE_OK:
        {
            // If we get here, the SQL statement doesn't return data and just executes. Don't run it again because it has already been executed.
            // But do set the modified flag because statements that don't return data, often modify the database.

            QString stmtHasChangedDatabase;
            if(query_type == InsertStatement || query_type == UpdateStatement || query_type == DeleteStatement)
                stmtHasChangedDatabase = tr(", %1 rows affected").arg(sqlite3_changes(pDb.get()));

            releaseDbAccess();

            lk.lock();

            // Attach/Detach statements don't modify the original database
            if(query_type != StatementType::AttachStatement && query_type != StatementType::DetachStatement)
                modified = true;

            may_continue_with_execution = false;

            auto time_end = std::chrono::high_resolution_clock::now();
            auto time_in_ms = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start) + time_for_prepare_in_ms;
            emit statementExecuted(tr("query executed successfully. Took %1ms%2").arg(time_in_ms.count()).arg(stmtHasChangedDatabase),
                                   execute_current_position, end_of_current_statement_position);

            // Make sure the next statement isn't executed until we're told to do so
            if(interrupt_after_statements)
                cv.wait(lk, [this](){ return may_continue_with_execution; });
            lk.unlock();
            break;
        }
        default:
            error = QString::fromUtf8(sqlite3_errmsg(pDb.get()));
        }
    } else if(sql3status == SQLITE_AUTH && getQueryType(executed_query) == AttachStatement) {
        error = DBBrowserDB::attachNotSupportedMessage();
    } else {
        error = QString::fromUtf8(sqlite3_errmsg(pDb.get()));
    }

    // Release the database
    lk.lock();
    releaseDbAccess();

    // Release savepoints now if they weren't needed. We need to do this here because there are some rare cases where the next statement might
    // be affected by what is only a temporary and unnecessary savepoint. For example in this case:
    // ATTACH 'xxx' AS 'db2'
    // SELECT * FROM db2.xy;    -- Savepoint created here
    // DETACH db2;              -- Savepoint makes this statement fail
    //
    // Note that a revert would also work for most cases, but we have to take into account that there are SELECT queries running functions
    // which might have side effects. In those cases, it is better to err in the safe side by releasing the savepoint and immediately
    // saving that side effect, than preventing the user to use those functions in our application.
    // Examples of those queries can be found in the Spatialite extension:
    // SELECT InitSpatialMetaData()
    // SELECT RenameTable('main','Table1','Table2')
    if(!modified && !was_dirty && savepoint_created)
    {
        db.releaseSavepoint();
        db.releaseUndoSavepoint();
        savepoint_created = false;
    }

    if(!error.isEmpty())
    {
        emit statementErrored(error, execute_current_position, end_of_current_statement_position);
        stopExecution();
        return false;
    }
    // Update the start position for the next statement and check if we are at
    // the end of the part we want to execute. If so, stop the execution now.
    execute_current_position = end_of_current_statement_position;
    if(execute_current_position >= execute_to_position)
    {
        stopExecution();
        return false;
    }

    return true;
}

void RunSql::stopExecution()
{
    execute_current_position = 0;
    execute_to_position = 0;
    may_continue_with_execution = false;
    queries_left_to_execute.clear();
}

RunSql::StatementType RunSql::getQueryType(const QString& query_with_comments)
{
    // Helper function for getting the type of a given query

    // The text of a statement as handed out by SQLite includes any comments in front of it. Skip them, otherwise
    // something like "-- compact\nVACUUM;" isn't recognised as what it is.
    int start = 0;
    for(;;)
    {
        while(start < query_with_comments.length() && query_with_comments.at(start).isSpace())
            start++;

        if(query_with_comments.mid(start, 2) == QLatin1String("--"))
        {
            start = query_with_comments.indexOf('\n', start);
            if(start == -1)
                return OtherStatement;
        } else if(query_with_comments.mid(start, 2) == QLatin1String("/*")) {
            start = query_with_comments.indexOf(QLatin1String("*/"), start + 2);
            if(start == -1)
                return OtherStatement;
            start += 2;
        } else {
            break;
        }
    }
    const QString query = query_with_comments.mid(start);

    if(query.startsWith("SELECT", Qt::CaseInsensitive)) return SelectStatement;
    if(query.startsWith("ALTER", Qt::CaseInsensitive)) return AlterStatement;
    if(query.startsWith("DROP", Qt::CaseInsensitive)) return DropStatement;
    if(query.startsWith("ROLLBACK", Qt::CaseInsensitive)) return RollbackStatement;
    if(query.startsWith("PRAGMA", Qt::CaseInsensitive)) return PragmaStatement;
    if(query.startsWith("VACUUM", Qt::CaseInsensitive)) return VacuumStatement;
    if(query.startsWith("INSERT", Qt::CaseInsensitive)) return InsertStatement;
    if(query.startsWith("UPDATE", Qt::CaseInsensitive)) return UpdateStatement;
    if(query.startsWith("DELETE", Qt::CaseInsensitive)) return DeleteStatement;
    if(query.startsWith("CREATE", Qt::CaseInsensitive)) return CreateStatement;
    if(query.startsWith("ATTACH", Qt::CaseInsensitive)) return AttachStatement;
    if(query.startsWith("DETACH", Qt::CaseInsensitive)) return DetachStatement;
    if(query.startsWith("ANALYZE", Qt::CaseInsensitive)) return AnalyzeStatement;

    return OtherStatement;
}

void RunSql::getCurrentLineRange(const QByteArray& sql, int line_start, int& execute_from_position, int& execute_to_position)
{
    // The end position is the last character of the line. If the statement(s) continue(s) into the next line, SQLite will execute it/them anyway
    // and we'll stop afterwards.
    execute_to_position = line_start;
    while(execute_to_position < sql.length() && sql.at(execute_to_position) != '\n' && sql.at(execute_to_position) != '\r')
        execute_to_position++;

    // The start position is the first character of the line, except for those cases where we're in the middle of a statement which started
    // on one the previous lines. In that case the start position is actually a bit earlier.
    const int last_semicolon = sql.left(line_start).lastIndexOf(';');
    if(last_semicolon != -1)
        execute_from_position = last_semicolon + 1;
    else
        execute_from_position = 0;     // No semicolon before the current line, execute from the first line.
}

int RunSql::findStatementStart(const QByteArray& sql, int position)
{
    const int length = sql.length();
    while(position < length)
    {
        const char c = sql.at(position);
        if(c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r' || c == ';')
        {
            position++;
        } else if(c == '-' && position + 1 < length && sql.at(position + 1) == '-') {
            // Comment until the end of the line
            const int end = sql.indexOf('\n', position);
            position = (end == -1) ? length : end + 1;
        } else if(c == '/' && position + 1 < length && sql.at(position + 1) == '*') {
            // Comment until the closing characters. It does not need to be closed.
            const int end = sql.indexOf("*/", position + 2);
            position = (end == -1) ? length : end + 2;
        } else {
            break;
        }
    }

    return position;
}

void RunSql::acquireDbAccess()
{
    pDb = db.get(tr("executing query"), true);
}

void RunSql::releaseDbAccess()
{
    pDb = nullptr;
}
