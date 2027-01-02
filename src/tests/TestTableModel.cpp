#include <QtTest/QTest>
#include <QtTest/QSignalSpy>
#include <QApplication>
#include <QTemporaryDir>
#include <QFile>

#include "TestTableModel.h"
#include "../sqlitedb.h"
#include "../sqlitetablemodel.h"
#include "../RunSql.h"
#include "../Settings.h"
#include "../sql/ObjectIdentifier.h"

namespace
{
const int rowCount = 100;

// Column 0 of the model is the rowid column, so the 'val' column is column 2.
// Creates a table with rowCount rows and returns a model showing it. The prefetch size is set small enough that
// most rows are not loaded into the cache when the model is created.
struct Fixture
{
    QTemporaryDir dir;
    DBBrowserDB db;
    std::unique_ptr<SqliteTableModel> model;

    Fixture()
    {
        Settings::setValue("db", "prefetchsize", 10);
        // Open an empty file instead of using create(), which closes the database handle twice
        const QString filename = dir.filePath("test.db");
        QFile(filename).open(QIODevice::WriteOnly);
        db.open(filename);
        db.executeSQL("CREATE TABLE t (id INTEGER PRIMARY KEY, val TEXT);");
        db.executeSQL("WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x+1 FROM c WHERE x < " + std::to_string(rowCount) +
                      ") INSERT INTO t(id, val) SELECT x, 'v' || x FROM c;");
        model = std::make_unique<SqliteTableModel>(db, nullptr, QString(), true);
        model->setQuery(sqlb::Query(sqlb::ObjectIdentifier("main", "t")));
        model->waitUntilIdle();
        // The worker reports back through queued connections
        QTRY_VERIFY_WITH_TIMEOUT(model->rowCount() == rowCount, 5000);
        model->waitUntilIdle();
        QCoreApplication::processEvents();
    }
};
}

void TestTableModel::setDataOnCachedRow()
{
    Fixture f;
    QCOMPARE(f.model->rowCount(), rowCount);

    const QModelIndex idx = f.model->index(0, 2);
    QVERIFY(f.model->setData(idx, "changed"));
    QCOMPARE(f.model->data(idx, Qt::EditRole).toString(), QString("changed"));
}

void TestTableModel::setDataOnUncachedRowLoadsRowAndUpdates()
{
    Fixture f;
    QCOMPARE(f.model->rowCount(), rowCount);

    // Rows beyond the first chunk are valid model rows, but not in the cache yet. Editing them (e.g. by pasting a
    // large clipboard) used to throw std::out_of_range from the cache lookup and terminate the application.
    const QModelIndex idx = f.model->index(rowCount - 1, 2);
    try {
        QVERIFY(f.model->setData(idx, "changed"));
    } catch(const std::exception& e) {
        QFAIL(qPrintable(QString("setData threw: ") + e.what()));
    }
    QCOMPARE(f.model->data(idx, Qt::EditRole).toString(), QString("changed"));
}

void TestTableModel::dumpViewWithTrailingComment()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    DBBrowserDB source;
    QVERIFY(source.open(":memory:"));
    QVERIFY(source.executeSQL("CREATE TABLE t (value INTEGER);"));
    QVERIFY(source.executeSQL("INSERT INTO t VALUES (42);"));
    QVERIFY(source.executeSQL("CREATE VIEW v AS SELECT value FROM t -- comment\n;"));

    QFile dump(dir.filePath("export.sql"));
    QVERIFY(source.dump(dump.fileName(), {"t", "v"}, false, false, false, true, true, true));
    QVERIFY(dump.open(QIODevice::ReadOnly));

    DBBrowserDB restored;
    QVERIFY(restored.open(":memory:"));
    QVERIFY2(restored.executeMultiSQL(dump.readAll(), false), qPrintable(restored.lastError()));
    QCOMPARE(restored.querySingleValueFromDb("SELECT value FROM v"), QByteArray("42"));
}

void TestTableModel::returningClause_data()
{
    QTest::addColumn<QString>("sql");
    QTest::addColumn<bool>("modifies");
    QTest::addColumn<QString>("returned");
    QTest::addColumn<QString>("valueAfterwards");   // Of the row with id 1

    QTest::newRow("insert") << "INSERT INTO t VALUES(1000, 'x') RETURNING id;" << true << "1000" << "v1";
    QTest::newRow("replace") << "REPLACE INTO t VALUES(1, 'x') RETURNING id;" << true << "1" << "x";
    QTest::newRow("with insert") << "WITH c(v) AS (VALUES('x')) INSERT INTO t SELECT 1000, v FROM c RETURNING id;" << true << "1000" << "v1";
    QTest::newRow("with update") << "WITH c(v) AS (VALUES('x')) UPDATE t SET val = (SELECT v FROM c) WHERE id = 1 RETURNING val;" << true << "x" << "x";
    QTest::newRow("with delete") << "WITH c(v) AS (VALUES(1)) DELETE FROM t WHERE id IN (SELECT v FROM c) RETURNING id;" << true << "1" << "";
    QTest::newRow("comment") << "-- Comment\nUPDATE t SET val = 'x' WHERE id = 1 RETURNING val;" << true << "x" << "x";

    QTest::newRow("select") << "SELECT val FROM t WHERE id = 1;" << false << "v1" << "v1";
    QTest::newRow("with select") << "WITH c(v) AS (VALUES('x')) SELECT v FROM c;" << false << "x" << "v1";
    QTest::newRow("explain query plan") << "EXPLAIN QUERY PLAN DELETE FROM t WHERE id = 1;" << false << QString() << "v1";
    QTest::newRow("explain query plan returning") << "EXPLAIN QUERY PLAN DELETE FROM t WHERE id = 1 RETURNING id;" << false << QString() << "v1";
    QTest::newRow("pragma") << "PRAGMA journal_mode;" << false << "delete" << "v1";
    QTest::newRow("pragma comment") << "-- Comment\nPRAGMA journal_mode;" << false << "delete" << "v1";
}

void TestTableModel::returningClause()
{
    QFETCH(QString, sql);
    QFETCH(bool, modifies);
    QFETCH(QString, returned);
    QFETCH(QString, valueAfterwards);

    Fixture f;
    QVERIFY(f.db.releaseAllSavepoints());
    QVERIFY(!f.db.getDirty());

    // Like in the main window, the statement is first handed to RunSql. This doesn't execute statements which return data but
    // it needs to keep the savepoint if the statement is going to modify the database, so the changes can be reverted.
    RunSql run(f.db, sql, 0, sql.size());
    QSignalSpy spy(&run, &RunSql::statementReturnsRows);
    run.start();
    QVERIFY(run.wait(5000));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(f.db.getDirty(), modifies);

    // The model then executes the statement and loads the returned rows
    f.model->setQuery(sql);
    QTRY_COMPARE_WITH_TIMEOUT(f.model->rowCount(), 1, 5000);
    f.model->waitUntilIdle();
    QVERIFY(!f.model->hasError());
    if(!returned.isNull())
        QCOMPARE(f.model->data(f.model->index(0, 0), Qt::EditRole).toString(), returned);
    QCOMPARE(QString(f.db.querySingleValueFromDb("SELECT val FROM t WHERE id = 1;")), valueAfterwards);

    // It can be reverted
    QVERIFY(f.db.revertAll());
    QCOMPARE(QString(f.db.querySingleValueFromDb("SELECT val FROM t WHERE id = 1;")), QString("v1"));
    QCOMPARE(QString(f.db.querySingleValueFromDb("SELECT COUNT(*) FROM t;")), QString::number(rowCount));
}

void TestTableModel::dumpDamagedDatabase()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString dbFile = dir.filePath("damaged.db");
    const QString sqlFile = dir.filePath("dump.sql");
    const std::vector<std::string> tables = {"big", "small"};
    const int bigRows = 1000;

    int pageSize = 0;
    int bigPages = 0;
    {
        DBBrowserDB db;
        QVERIFY(QFile(dbFile).open(QIODevice::WriteOnly));    // see Fixture for why this doesn't use create()
        QVERIFY(db.open(dbFile));
        QVERIFY(db.executeSQL("CREATE TABLE big(id INTEGER PRIMARY KEY, val TEXT);"));
        QVERIFY(db.executeSQL("WITH RECURSIVE c(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM c WHERE i < " + std::to_string(bigRows) + ") "
                              "INSERT INTO big SELECT i, printf('%0500d', i) FROM c;"));
        QVERIFY(db.releaseAllSavepoints());
        pageSize = db.querySingleValueFromDb("PRAGMA page_size;").toInt();
        bigPages = db.querySingleValueFromDb("PRAGMA page_count;").toInt();
        QVERIFY(db.executeSQL("CREATE TABLE small(id INTEGER PRIMARY KEY);"));
        QVERIFY(db.executeSQL("INSERT INTO small VALUES(1), (2);"));
        QVERIFY(db.releaseAllSavepoints());
        db.updateSchema();

        QStringList incompleteTables;
        QVERIFY(db.dump(sqlFile, tables, false, false, false, true, true, true, &incompleteTables));
        QVERIFY(incompleteTables.isEmpty());
        QVERIFY(db.close());
    }

    QFile file(dbFile);
    QVERIFY(file.open(QIODevice::ReadWrite));
    QVERIFY(file.seek(static_cast<qint64>(pageSize) * (bigPages / 2)));
    QCOMPARE(file.write(QByteArray(pageSize, '\xff')), static_cast<qint64>(pageSize));
    file.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QStringList incompleteTables;
    QVERIFY(!db.dump(sqlFile, tables, false, false, false, true, true, true, &incompleteTables));
    QCOMPARE(incompleteTables.size(), 1);
    QVERIFY(incompleteTables.at(0).startsWith("big: "));

    // Everything that can be read is still exported
    QFile dump(sqlFile);
    QVERIFY(dump.open(QIODevice::ReadOnly | QIODevice::Text));
    const QByteArray sql = dump.readAll();
    const int exported = sql.count("INSERT INTO \"big\"");
    QVERIFY(exported > 0 && exported < bigRows);
    QCOMPARE(sql.count("INSERT INTO \"small\""), 2);
    QVERIFY(sql.endsWith("COMMIT;\n"));
}

int main(int argc, char* argv[])
{
    // The model needs a QApplication, but the tests must also run on machines without a display (e.g. CI)
    if(qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");

    QApplication app(argc, argv);
    TestTableModel test;
    return QTest::qExec(&test, argc, argv);
}
