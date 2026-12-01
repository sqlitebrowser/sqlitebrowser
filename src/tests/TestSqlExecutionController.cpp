#include "TestSqlExecutionController.h"

#include "../SqlExecutionController.h"
#include "../sqlitedb.h"
#include "../sqlitetablemodel.h"

#include <QApplication>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest/QtTest>

QTEST_MAIN(TestSqlExecutionController)

namespace
{

struct Fixture
{
    QTemporaryDir dir;
    DBBrowserDB db;
    SqliteTableModel model;
    SqlExecutionController controller;
    QSignalSpy finished;

    struct Entry { bool ok; QString message; };
    std::vector<Entry> log;
    int rowsLoaded = 0;
    int nonRowStatements = 0;

    Fixture()
        : model(db)
        , controller(db)
        , finished(&controller, &SqlExecutionController::finished)
    {
        if(!dir.isValid() || !db.create(dir.filePath("test.db")))
            qFatal("Could not set up the test database");
        if(!db.executeSQL("CREATE TABLE t(a INTEGER); INSERT INTO t VALUES(1); INSERT INTO t VALUES(2);", false))
            qFatal("Could not fill the test database");
    }
    ~Fixture()
    {
        controller.stop();
        db.releaseAllSavepoints();
        db.close();
    }

    void run(const QString& sql)
    {
        SqlExecutionController::Callbacks cb;
        cb.onLog = [this](bool ok, const QString& message, int, int) { log.push_back({ok, message}); };
        cb.onRowsLoaded = [this]() { rowsLoaded++; };
        cb.onStatementFinished = [this]() { nonRowStatements++; };
        cb.onConfirmPragmaOrVacuum = []() { return true; };
        controller.execute(model, sql, 0, sql.toUtf8().length(), true, cb);
        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 10000);
    }
};

}

void TestSqlExecutionController::rowsAreLoadedIntoModel()
{
    Fixture f;
    f.run("SELECT a FROM t ORDER BY a;");

    QCOMPARE(f.rowsLoaded, 1);
    QCOMPARE(f.nonRowStatements, 0);
    QVERIFY(!f.model.hasError());
    QCOMPARE(f.model.rowCount(), 2);
    QCOMPARE(f.log.size(), size_t(1));
    QVERIFY(f.log.front().ok);
}

void TestSqlExecutionController::errorStopsExecution()
{
    Fixture f;
    f.run("SELECT * FROM missing_table; INSERT INTO t VALUES(3);");

    // The error is reported and the second statement must never run
    QCOMPARE(f.log.size(), size_t(1));
    QVERIFY(!f.log.front().ok);

    f.controller.stop();
    QCOMPARE(f.db.querySingleValueFromDb("SELECT count(*) FROM t"), QString("2"));
}

void TestSqlExecutionController::statementsWithoutRowsAreLogged()
{
    Fixture f;
    f.run("INSERT INTO t VALUES(3); INSERT INTO t VALUES(4);");

    QCOMPARE(f.nonRowStatements, 2);
    QCOMPARE(f.rowsLoaded, 0);
    QCOMPARE(f.log.size(), size_t(2));
    QVERIFY(f.log[0].ok && f.log[1].ok);
}
