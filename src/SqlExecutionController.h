#ifndef SQLEXECUTIONCONTROLLER_H
#define SQLEXECUTIONCONTROLLER_H

#include "RunSql.h"
#include "sqlitetablemodel.h"

#include <QObject>
#include <QString>
#include <functional>
#include <memory>

class DBBrowserDB;

// Coordinates headless execution of SQL scripts via RunSql and SqliteTableModel,
// reporting statement results, row-returning queries, and errors via callbacks.
class SqlExecutionController : public QObject
{
    Q_OBJECT

public:
    using LogCallback = std::function<void(bool ok, const QString& message, int fromPosition, int toPosition)>;
    using ConfirmCallback = std::function<bool()>;

    SqlExecutionController(DBBrowserDB& db, SqliteTableModel& model, QObject* parent = nullptr);
    ~SqlExecutionController() override;

    void execute(const QString& sql, int fromPosition, int toPosition, bool interruptAfterStatements,
                 LogCallback onLog, ConfirmCallback onConfirmPragmaOrVacuum = nullptr);
    void stop();
    bool isRunning() const;

signals:
    void finished();
    void structureUpdated();

private:
    DBBrowserDB& m_db;
    SqliteTableModel& m_model;
    std::unique_ptr<RunSql> m_worker;
};

#endif // SQLEXECUTIONCONTROLLER_H
