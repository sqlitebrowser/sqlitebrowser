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

void TestTableModel::alterTableUsedByOtherObjects_data()
{
    QTest::addColumn<QString>("objects");
    QTest::addColumn<QString>("query");             // Uses the objects after the table has been changed
    QTest::addColumn<QString>("expected");
    QTest::addColumn<QString>("legacyAlterTable");  // Setting of the user, which must be kept

    QTest::newRow("no other object") << "" << "SELECT count(*) FROM p;" << "2" << "0";
    QTest::newRow("double-quoted string") << "CREATE TABLE d(x CHECK(x <> \"text\"));" << "SELECT count(*) FROM p;" << "2" << "0";
    QTest::newRow("view") << "CREATE VIEW v AS SELECT val FROM p WHERE id = 1;" << "SELECT val FROM v;" << "one" << "0";
    QTest::newRow("view, legacy setting enabled") << "CREATE VIEW v AS SELECT val FROM p WHERE id = 1;" << "SELECT val FROM v;" << "one" << "1";
    QTest::newRow("view using a view") << "CREATE VIEW v AS SELECT val FROM p WHERE id = 1; CREATE VIEW w AS SELECT val FROM v;"
        << "SELECT val FROM w;" << "one" << "0";
    QTest::newRow("trigger of another table") << "CREATE TRIGGER tr AFTER INSERT ON c BEGIN INSERT INTO p(id, val) VALUES(new.x, 'new'); END;"
        << "INSERT INTO c(x) VALUES(3); SELECT val FROM p WHERE id = 3;" << "new" << "0";
    QTest::newRow("trigger of the table") << "CREATE TRIGGER tr AFTER INSERT ON p BEGIN INSERT INTO c(x) VALUES(new.id); END;"
        << "INSERT INTO p(id) VALUES(3); SELECT max(x) FROM c;" << "3" << "0";
    QTest::newRow("foreign keys") << "CREATE TABLE f(pid INTEGER REFERENCES p(id)); INSERT INTO f VALUES(1); CREATE VIEW v AS SELECT val FROM p;"
        << "SELECT (SELECT \"table\" FROM pragma_foreign_key_list('f')) || (SELECT \"table\" FROM pragma_foreign_key_list('p'));" << "pp" << "0";

    QString similarNames;
    for(int i=1;i<=500;i++)
        similarNames += QString("CREATE TABLE sqlb_temp_table_%1_renamed(x);").arg(i);
    QTest::newRow("tables named like temporary ones") << similarNames << "SELECT count(*) FROM p;" << "2" << "0";
}

void TestTableModel::alterTableUsedByOtherObjects()
{
    QFETCH(QString, objects);
    QFETCH(QString, query);
    QFETCH(QString, expected);
    QFETCH(QString, legacyAlterTable);

    DBBrowserDB db;
    QVERIFY(db.open(":memory:"));
    // The main window disables foreign keys, too, before editing a table
    QVERIFY(db.setPragma("foreign_keys", "0"));
    QVERIFY(db.setPragma("legacy_alter_table", legacyAlterTable));
    QVERIFY(db.executeSQL("CREATE TABLE p(id INTEGER PRIMARY KEY, val, parent INTEGER REFERENCES p(id));"));
    QVERIFY(db.executeSQL("CREATE TABLE c(x INTEGER);"));
    QVERIFY(db.executeSQL("INSERT INTO p VALUES(1, 'one', NULL), (2, 'two', 1);"));
    QVERIFY(db.executeSQL(objects.toStdString()));
    QVERIFY(db.releaseAllSavepoints());
    db.updateSchema();

    // Like in the dialog for editing a table, there already is a savepoint
    QVERIFY(db.setSavepoint());

    // Changing the type of a column requires creating a new table and replacing the old one with it
    const sqlb::ObjectIdentifier name("main", "p");
    sqlb::Table table(*db.getTableByName(name));
    sqlb::findField(table, "val")->setType("TEXT");
    sqlb::findField(table, "val")->setCheck("val <> \"text\"");
    QVERIFY2(db.alterTable(name, table, {}), qPrintable(db.lastError()));

    QCOMPARE(db.getPragma("legacy_alter_table"), legacyAlterTable);
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT group_concat(id || val || ifnull(parent, '')) FROM p;")), QString("1one,2two1"));
    const auto typeQuery = "SELECT type FROM pragma_table_info('p') WHERE name = 'val';";
    QCOMPARE(QString(db.querySingleValueFromDb(typeQuery)), QString("TEXT"));

    // Changing the pragma must not have saved the changes
    QVERIFY(db.getDirty());

    const int split = query.indexOf(';') + 1;
    if(split < query.size())
        QVERIFY2(db.executeSQL(query.left(split).toStdString()), qPrintable(db.lastError()));
    QCOMPARE(QString(db.querySingleValueFromDb(query.mid(split < query.size() ? split : 0).toStdString())), expected);

    QVERIFY(db.revertAll());
    QCOMPARE(QString(db.querySingleValueFromDb(typeQuery)), QString());
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT count(*) FROM p;")), QString("2"));
}

void TestTableModel::alterTableRemoveColumn_data()
{
    QTest::addColumn<QString>("objects");
    QTest::addColumn<QString>("error");     // Empty if the column can be removed
    QTest::addColumn<QString>("legacyAlterTable");

    QTest::newRow("view not using the column") << "CREATE VIEW v AS SELECT id FROM p;" << "" << "0";
    QTest::newRow("view selecting all columns") << "CREATE VIEW v AS SELECT * FROM p;" << "" << "0";
    QTest::newRow("view") << "CREATE VIEW v AS SELECT val FROM p;" << "error in view v" << "0";
    QTest::newRow("trigger of another table") << "CREATE TRIGGER tr AFTER INSERT ON c BEGIN DELETE FROM p WHERE val = new.x; END;" << "error in trigger tr" << "0";
    QTest::newRow("view, quoted column") << "CREATE VIEW v AS SELECT \"id\", \"val\" FROM \"p\";" << "error in view v" << "0";
    QTest::newRow("trigger of another table, quoted column")
        << "CREATE TRIGGER tr AFTER INSERT ON c BEGIN DELETE FROM p WHERE \"val\" = new.x; END;" << "error in trigger tr" << "0";
    QTest::newRow("view with double-quoted string") << "CREATE VIEW v AS SELECT id, \"text\" FROM p;" << "" << "0";
    QTest::newRow("view which is broken already") << "CREATE VIEW v AS SELECT x FROM missing;" << "error in view v" << "0";

    // Without the check the column can be removed, even if this breaks a view
    QTest::newRow("view, legacy setting enabled") << "CREATE VIEW v AS SELECT val FROM p;" << "" << "1";
    QTest::newRow("view which is broken already, legacy setting enabled") << "CREATE VIEW v AS SELECT x FROM missing;" << "" << "1";
}

void TestTableModel::alterTableRemoveColumn()
{
    QFETCH(QString, objects);
    QFETCH(QString, error);
    QFETCH(QString, legacyAlterTable);

    DBBrowserDB db;
    QVERIFY(db.open(":memory:"));
    QVERIFY(db.setPragma("foreign_keys", "0"));
    QVERIFY(db.setPragma("legacy_alter_table", legacyAlterTable));
    QVERIFY(db.executeSQL("CREATE TABLE p(id INTEGER PRIMARY KEY, val);"));
    QVERIFY(db.executeSQL("CREATE TABLE c(x INTEGER);"));
    QVERIFY(db.executeSQL("INSERT INTO p VALUES(1, 'one');"));
    QVERIFY(db.executeSQL(objects.toStdString()));
    db.updateSchema();
    const auto schemaQuery = "SELECT group_concat(name || sql) FROM sqlite_master;";
    const QByteArray schemaBefore = db.querySingleValueFromDb(schemaQuery);

    const sqlb::ObjectIdentifier name("main", "p");
    sqlb::Table table(*db.getTableByName(name));
    sqlb::removeField(table, "val");
    const bool ok = db.alterTable(name, table, {{"val", QString()}});

    QCOMPARE(ok, error.isEmpty());
    if(!ok)
    {
        // The table must be unchanged
        QVERIFY2(db.lastError().contains(error), qPrintable(db.lastError()));
        QCOMPARE(db.querySingleValueFromDb(schemaQuery), schemaBefore);
    }
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT count(*) FROM pragma_table_info('p');")), QString(ok ? "1" : "2"));
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT id FROM p;")), QString("1"));
    QCOMPARE(db.getPragma("legacy_alter_table"), legacyAlterTable);

    // Nothing is left over from the checks, and strings in double quotes are still accepted
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT \"text\";")), QString("text"));
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT count(*) FROM sqlite_master WHERE name LIKE 'sqlb_temp%';")), QString("0"));
}

void TestTableModel::alterTableMoveToOtherSchema()
{
    DBBrowserDB db;
    QVERIFY(db.open(":memory:"));
    QVERIFY(db.setPragma("foreign_keys", "0"));
    QVERIFY(db.executeSQL("ATTACH ':memory:' AS other;", false));
    QVERIFY(db.executeSQL("CREATE TABLE p(id INTEGER PRIMARY KEY, val);"));
    QVERIFY(db.executeSQL("INSERT INTO p VALUES(1, 'one');"));
    QVERIFY(db.executeSQL("CREATE VIEW v AS SELECT val FROM p;"));
    db.updateSchema();

    // The view can't use the table in the other schema
    const sqlb::ObjectIdentifier name("main", "p");
    const sqlb::Table table(*db.getTableByName(name));
    QVERIFY(!db.alterTable(name, table, {}, "other"));
    QVERIFY2(db.lastError().contains("error in view v"), qPrintable(db.lastError()));
    QCOMPARE(QString(db.querySingleValueFromDb("SELECT val FROM v;")), QString("one"));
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
