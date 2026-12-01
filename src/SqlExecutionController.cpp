#include "SqlExecutionController.h"
#include "sqlitedb.h"

#include <chrono>

SqlExecutionController::SqlExecutionController(DBBrowserDB& db, QObject* parent)
    : QObject(parent)
    , m_db(db)
{
}

SqlExecutionController::~SqlExecutionController()
{
    stop();
}

void SqlExecutionController::execute(SqliteTableModel& model, const QString& sql, int fromPosition, int toPosition,
                                     bool interruptAfterStatements, Callbacks callbacks)
{
    stop();

    m_worker = std::make_unique<RunSql>(m_db, sql, fromPosition, toPosition, interruptAfterStatements);
    RunSql* worker = m_worker.get();
    auto* modelPtr = &model;

    connect(worker, &RunSql::structureUpdated, this, &SqlExecutionController::structureUpdated, Qt::QueuedConnection);

    // On errors execution stops, the next statement is only started after successful ones
    connect(worker, &RunSql::statementErrored, this, [callbacks](const QString& message, int from_pos, int to_pos) {
        if(callbacks.onStatementFinished)
            callbacks.onStatementFinished();
        if(callbacks.onLog)
            callbacks.onLog(false, message, from_pos, to_pos);
    }, Qt::QueuedConnection);

    connect(worker, &RunSql::statementExecuted, this, [this, worker, callbacks](const QString& message, int from_pos, int to_pos) {
        if(callbacks.onStatementFinished)
            callbacks.onStatementFinished();
        if(callbacks.onLog)
            callbacks.onLog(true, message, from_pos, to_pos);
        if(m_worker.get() == worker)
            worker->startNextStatement();
    }, Qt::QueuedConnection);

    connect(worker, &RunSql::statementReturnsRows, this, [this, worker, modelPtr, callbacks](const QString& query, int from_pos, int to_pos, qint64 time_in_ms_so_far) {
        auto time_start = std::chrono::high_resolution_clock::now();

        if(callbacks.onBeforeRows)
            callbacks.onBeforeRows(query);
        modelPtr->setQuery(query);

        // Wait until the initial loading of data (= first chunk and row count) has been performed
        auto conn = std::make_shared<QMetaObject::Connection>();
        *conn = connect(modelPtr, &SqliteTableModel::finishedFetch, this, [=](int begin, int end) {
            // Skip callback if it's a chunk load
            if(begin == 0 && end > 0)
                return;
            disconnect(*conn);

            if(callbacks.onRowsLoaded)
                callbacks.onRowsLoaded();

            auto time_end = std::chrono::high_resolution_clock::now();
            auto time_in_ms = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start);
            if(callbacks.onLog) {
                if(modelPtr->hasError())
                    callbacks.onLog(false, modelPtr->lastError(), from_pos, to_pos);
                else
                    callbacks.onLog(true, tr("%1 rows returned in %2ms").arg(modelPtr->rowCount()).arg(time_in_ms.count() + time_in_ms_so_far), from_pos, to_pos);
            }
            if(m_worker.get() == worker)
                worker->startNextStatement();
        });
    }, Qt::QueuedConnection);

    if(callbacks.onConfirmPragmaOrVacuum) {
        connect(worker, &RunSql::confirmSaveBeforePragmaOrVacuum, this, [worker, callbacks]() {
            if(!callbacks.onConfirmPragmaOrVacuum())
                worker->stop();
        }, Qt::BlockingQueuedConnection);
    }

    connect(worker, &RunSql::finished, this, &SqlExecutionController::finished, Qt::QueuedConnection);

    worker->start();
}

void SqlExecutionController::stop()
{
    if(m_worker) {
        m_worker->stop();
        m_worker->wait();
    }
}

bool SqlExecutionController::isRunning() const
{
    return m_worker && m_worker->isRunning();
}
