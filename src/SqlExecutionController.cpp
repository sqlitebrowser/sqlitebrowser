#include "SqlExecutionController.h"
#include "sqlitedb.h"

#include <chrono>

SqlExecutionController::SqlExecutionController(DBBrowserDB& db, SqliteTableModel& model, QObject* parent)
    : QObject(parent)
    , m_db(db)
    , m_model(model)
{
}

SqlExecutionController::~SqlExecutionController()
{
    stop();
}

void SqlExecutionController::execute(const QString& sql, int fromPosition, int toPosition, bool interruptAfterStatements,
                                     LogCallback onLog, ConfirmCallback onConfirmPragmaOrVacuum)
{
    stop();

    m_worker = std::make_unique<RunSql>(m_db, sql, fromPosition, toPosition, interruptAfterStatements);

    connect(m_worker.get(), &RunSql::structureUpdated, this, &SqlExecutionController::structureUpdated);

    connect(m_worker.get(), &RunSql::statementErrored, this, [this, onLog](const QString& message, int from_pos, int to_pos) {
        if(onLog)
            onLog(false, message, from_pos, to_pos);
        if(m_worker)
            m_worker->startNextStatement();
    }, Qt::QueuedConnection);

    connect(m_worker.get(), &RunSql::statementExecuted, this, [this, onLog](const QString& message, int from_pos, int to_pos) {
        if(onLog)
            onLog(true, message, from_pos, to_pos);
        if(m_worker)
            m_worker->startNextStatement();
    }, Qt::QueuedConnection);

    connect(m_worker.get(), &RunSql::statementReturnsRows, this, [this, onLog](const QString& query, int from_pos, int to_pos, qint64 time_in_ms_so_far) {
        auto time_start = std::chrono::high_resolution_clock::now();
        m_model.setQuery(query);

        auto conn = std::make_shared<QMetaObject::Connection>();
        *conn = connect(&m_model, &SqliteTableModel::finishedFetch, this, [this, conn, onLog, from_pos, to_pos, time_start, time_in_ms_so_far](int begin, int end) {
            if(begin == 0 && end > 0)
                return;
            disconnect(*conn);

            auto time_end = std::chrono::high_resolution_clock::now();
            auto time_in_ms = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start);
            if(onLog) {
                if(m_model.hasError())
                    onLog(false, m_model.lastError(), from_pos, to_pos);
                else
                    onLog(true, tr("%1 rows returned in %2ms").arg(m_model.rowCount()).arg(time_in_ms.count() + time_in_ms_so_far), from_pos, to_pos);
            }
            if(m_worker)
                m_worker->startNextStatement();
        });
    }, Qt::QueuedConnection);

    if(onConfirmPragmaOrVacuum) {
        connect(m_worker.get(), &RunSql::confirmSaveBeforePragmaOrVacuum, this, [this, onConfirmPragmaOrVacuum]() {
            if(!onConfirmPragmaOrVacuum() && m_worker)
                m_worker->stop();
        }, Qt::BlockingQueuedConnection);
    }

    connect(m_worker.get(), &RunSql::finished, this, &SqlExecutionController::finished, Qt::QueuedConnection);

    m_worker->start();
}

void SqlExecutionController::stop()
{
    if(m_worker) {
        m_worker->stop();
        m_worker->wait();
        m_worker.reset();
    }
}

bool SqlExecutionController::isRunning() const
{
    return m_worker && m_worker->isRunning();
}
