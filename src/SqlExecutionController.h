#ifndef SQLEXECUTIONCONTROLLER_H
#define SQLEXECUTIONCONTROLLER_H

#include "RunSql.h"
#include "sqlitetablemodel.h"

#include <QObject>
#include <QString>
#include <functional>
#include <memory>

class DBBrowserDB;

// Coordinates execution of SQL scripts via RunSql and a SqliteTableModel, reporting statement results,
// row-returning queries and errors via callbacks. It contains no GUI code, so it can be tested headlessly.
class SqlExecutionController : public QObject
{
    Q_OBJECT

public:
    using LogCallback = std::function<void(bool ok, const QString& message, int fromPosition, int toPosition)>;
    using ConfirmCallback = std::function<bool()>;
    using QueryCallback = std::function<void(const QString& query)>;
    using VoidCallback = std::function<void()>;

    struct Callbacks
    {
        LogCallback onLog;                      // Called with the outcome of every statement
        ConfirmCallback onConfirmPragmaOrVacuum;// Return false to abort execution
        QueryCallback onBeforeRows;             // Called right before a row-returning query is handed to the model
        VoidCallback onRowsLoaded;              // Called once the model has loaded the result of a row-returning query
        VoidCallback onStatementFinished;       // Called for every statement that doesn't return rows (success or error), before the log callback
    };

    explicit SqlExecutionController(DBBrowserDB& db, QObject* parent = nullptr);
    ~SqlExecutionController() override;

    // Starts executing the given SQL range, results of row-returning statements are loaded into model.
    void execute(SqliteTableModel& model, const QString& sql, int fromPosition, int toPosition,
                 bool interruptAfterStatements, Callbacks callbacks);
    // Stops a running execution and waits for the worker to finish.
    void stop();
    bool isRunning() const;

signals:
    void finished();
    void structureUpdated();

private:
    DBBrowserDB& m_db;
    std::unique_ptr<RunSql> m_worker;
};

#endif // SQLEXECUTIONCONTROLLER_H
