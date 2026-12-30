#include "TestEditTableDialog.h"

#include "../EditTableDialog.h"
#include "../Settings.h"
#include "../sqlitedb.h"
#include "../sqltextedit.h"

#include <QApplication>
#include <QComboBox>
#include <QFile>
#include <QLineEdit>
#include <QStyleOptionViewItem>
#include <QTreeWidget>
#include <QtTest/QtTest>

QTEST_MAIN(TestEditTableDialog)

void TestEditTableDialog::initTestCase()
{
    QVERIFY(m_dir.isValid());

    // Do not read or modify the settings of the user
    Settings::setUserSettingsFile(m_dir.filePath("settings.ini"));

    // All SQL editors share the lexer, which belongs to the first one. In the application this is an editor in the main window.
    m_editor.reset(new SqlTextEdit);
}

void TestEditTableDialog::cleanupTestCase()
{
    m_editor.reset();
}

// Select the table, and optionally its field, in the editor for foreign keys, which is the last column
static void selectReferencedTable(QTreeWidget* fields, const QString& table, int row = 0, const QString& field = QString())
{
    const int column = fields->columnCount() - 1;
    const QModelIndex index = fields->model()->index(row, column);
    QAbstractItemDelegate* delegate = fields->itemDelegateForColumn(column);
    QVERIFY(delegate);
    QWidget* editor = delegate->createEditor(fields->viewport(), QStyleOptionViewItem(), index);
    QVERIFY(editor);
    delegate->setEditorData(editor, index);
    QComboBox* tables = editor->findChild<QComboBox*>();
    QVERIFY(tables);
    tables->setCurrentIndex(tables->findText(table));
    QCOMPARE(tables->currentText(), table);
    if(!field.isEmpty())
    {
        const auto boxes = editor->findChildren<QComboBox*>();
        QCOMPARE(boxes.size(), 2);
        boxes.last()->setCurrentText(field);
        QCOMPARE(boxes.last()->currentText(), field);
    }
    delegate->setModelData(editor, fields->model(), index);
    delete editor;
}

void TestEditTableDialog::foreignKeyWhileTypingName_data()
{
    QTest::addColumn<QString>("nameBefore");    // Typed before the foreign key is added
    QTest::addColumn<QString>("references");
    QTest::addColumn<QString>("nameAfter");     // Typed after that
    QTest::addColumn<QString>("expected");

    // The name of the other table is a part of the new name
    QTest::newRow("other table") << "" << "Route" << "RouteDestination" << "Route";
    QTest::newRow("other table, name started") << "Ro" << "Route" << "uteDestination" << "Route";

    // A foreign key to the table itself follows its name, also past the name of another table
    QTest::newRow("table itself") << "Tree" << "Tree" << "Node" << "TreeNode";
    QTest::newRow("table itself, past other table") << "Rout" << "Rout" << "eDestination" << "RouteDestination";
}

void TestEditTableDialog::foreignKeyWhileTypingName()
{
    QFETCH(QString, nameBefore);
    QFETCH(QString, references);
    QFETCH(QString, nameAfter);
    QFETCH(QString, expected);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE Route(id INTEGER PRIMARY KEY);"));
    db.updateSchema();

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", ""), true);
    QLineEdit* name = dialog.findChild<QLineEdit*>("editTableName");
    QTreeWidget* fields = dialog.findChild<QTreeWidget*>("treeWidget");
    SqlTextEdit* sql = dialog.findChild<SqlTextEdit*>("sqlTextEdit");
    QVERIFY(name && fields && sql);

    QTest::keyClicks(name, nameBefore);
    QVERIFY(QMetaObject::invokeMethod(&dialog, "addField"));
    QCOMPARE(fields->topLevelItemCount(), 1);

    selectReferencedTable(fields, references);
    if(QTest::currentTestFailed())
        return;
    QVERIFY2(sql->text().contains("REFERENCES \"" + references + "\""), qPrintable(sql->text()));

    name->end(false);
    QTest::keyClicks(name, nameAfter);
    QCOMPARE(name->text(), nameBefore + nameAfter);
    QVERIFY2(sql->text().contains("REFERENCES \"" + expected + "\""), qPrintable(sql->text()));
}

void TestEditTableDialog::foreignKeyChangedWhileNameIsEmpty()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE Route(id INTEGER PRIMARY KEY);"));
    db.updateSchema();

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", ""), true);
    QLineEdit* name = dialog.findChild<QLineEdit*>("editTableName");
    QTreeWidget* fields = dialog.findChild<QTreeWidget*>("treeWidget");
    SqlTextEdit* sql = dialog.findChild<SqlTextEdit*>("sqlTextEdit");
    QVERIFY(name && fields && sql);

    QTest::keyClicks(name, "Tree");
    QVERIFY(QMetaObject::invokeMethod(&dialog, "addField"));
    QCOMPARE(fields->topLevelItemCount(), 1);
    selectReferencedTable(fields, "Tree");
    if(QTest::currentTestFailed())
        return;

    name->selectAll();
    QTest::keyClick(name, Qt::Key_Backspace);
    QVERIFY(name->text().isEmpty());
    selectReferencedTable(fields, "Route");
    if(QTest::currentTestFailed())
        return;

    // The foreign key does not refer to the table itself any more
    QTest::keyClicks(name, "Node");
    QCOMPARE(name->text(), QString("Node"));
    QVERIFY2(sql->text().contains("REFERENCES \"Route\""), qPrintable(sql->text()));
}

void TestEditTableDialog::foreignKeyToItselfWhileNameIsEmpty_data()
{
    QTest::addColumn<QString>("nameBefore");    // Typed and removed again before the foreign key is added

    QTest::newRow("no name yet") << "";
    QTest::newRow("name removed") << "Tree";
}

void TestEditTableDialog::foreignKeyToItselfWhileNameIsEmpty()
{
    QFETCH(QString, nameBefore);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", ""), true);
    QLineEdit* name = dialog.findChild<QLineEdit*>("editTableName");
    QTreeWidget* fields = dialog.findChild<QTreeWidget*>("treeWidget");
    SqlTextEdit* sql = dialog.findChild<SqlTextEdit*>("sqlTextEdit");
    QVERIFY(name && fields && sql);

    QVERIFY(QMetaObject::invokeMethod(&dialog, "addField"));
    QVERIFY(QMetaObject::invokeMethod(&dialog, "addField"));
    QCOMPARE(fields->topLevelItemCount(), 2);

    QTest::keyClicks(name, nameBefore);
    name->selectAll();
    QTest::keyClick(name, Qt::Key_Backspace);
    QVERIFY(name->text().isEmpty());

    // The first entry is the table itself, which has no name yet
    selectReferencedTable(fields, "", 1, fields->topLevelItem(0)->text(0));
    if(QTest::currentTestFailed())
        return;

    QTest::keyClicks(name, "Node");
    QCOMPARE(name->text(), QString("Node"));
    QVERIFY2(sql->text().contains("REFERENCES \"Node\""), qPrintable(sql->text()));
}

void TestEditTableDialog::keepTable_data()
{
    QTest::addColumn<QString>("definition");
    QTest::addColumn<QString>("newName");

    const QString plain = "id INTEGER, name TEXT";
    const QString constraints = "id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL DEFAULT 'x' COLLATE NOCASE UNIQUE CHECK(name <> ''), "
                                "parent INTEGER REFERENCES Route(id), UNIQUE(name, parent), CHECK(parent > 0)";

    QTest::newRow("no change") << plain << "Route";
    QTest::newRow("no change, constraints") << constraints << "Route";
    QTest::newRow("rename") << plain << "Path";
    QTest::newRow("rename, constraints") << constraints << "Path";
}

// The table must not be created again if nothing or only its name is changed
void TestEditTableDialog::keepTable()
{
    QFETCH(QString, definition);
    QFETCH(QString, newName);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE Route(" + definition.toStdString() + ");"));
    QVERIFY(db.executeSQL("CREATE TABLE Other(id INTEGER);"));
    QVERIFY(db.executeSQL("INSERT INTO Route(id, name) VALUES(1, 'a'), (2, 'b');"));
    QVERIFY(db.executeSQL("DELETE FROM Route WHERE id = 2;"));
    db.updateSchema();

    const std::string rootPage = "SELECT rootpage FROM sqlite_master WHERE type = 'table' AND name = ";
    const QByteArray before = db.querySingleValueFromDb(rootPage + "'Route'");
    QVERIFY(!before.isEmpty());

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", "Route"), false);
    QLineEdit* name = dialog.findChild<QLineEdit*>("editTableName");
    QVERIFY(name);
    name->setText(newName);
    QVERIFY(QMetaObject::invokeMethod(&dialog, "accept"));
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));

    QCOMPARE(db.querySingleValueFromDb(rootPage + "'" + newName.toStdString() + "'"), before);
    if(definition.contains("AUTOINCREMENT"))
        QCOMPARE(db.querySingleValueFromDb("SELECT seq FROM sqlite_sequence WHERE name = '" + newName.toStdString() + "'"), QByteArray("2"));
}

void TestEditTableDialog::moveTable_data()
{
    QTest::addColumn<QString>("definition");

    QTest::newRow("plain") << "id INTEGER, name TEXT";
    QTest::newRow("primary key") << "id INTEGER PRIMARY KEY, name TEXT";
}

// Moving a table to another database is a change, also if its definition stays the same
void TestEditTableDialog::moveTable()
{
    QFETCH(QString, definition);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE Route(" + definition.toStdString() + ");"));
    QVERIFY(db.executeSQL("INSERT INTO Route VALUES(1, 'a');"));
    QVERIFY(db.executeSQL("CREATE TEMP TABLE Other(id INTEGER);"));
    db.updateSchema();

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", "Route"), false);
    QComboBox* schema = dialog.findChild<QComboBox*>("comboSchema");
    QVERIFY(schema);
    schema->setCurrentText("temp");
    QCOMPARE(schema->currentText(), QString("temp"));
    QVERIFY(QMetaObject::invokeMethod(&dialog, "accept"));
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));

    QCOMPARE(db.querySingleValueFromDb("SELECT count(*) FROM temp.Route"), QByteArray("1"));
    QCOMPARE(db.querySingleValueFromDb("SELECT count(*) FROM main.sqlite_master WHERE name = 'Route'"), QByteArray("0"));
}

void TestEditTableDialog::replaceColumn_data()
{
    QTest::addColumn<QString>("definition");
    QTest::addColumn<QString>("newName");

    QTest::newRow("plain") << "id INTEGER, name TEXT" << "Route";
    QTest::newRow("primary key") << "id INTEGER PRIMARY KEY, name TEXT" << "Route";
    QTest::newRow("primary key, rename table") << "id INTEGER PRIMARY KEY, name TEXT" << "Path";
}

// Deleting a column and adding a new one with the same name must delete the data, also if the definition of the table stays the same
void TestEditTableDialog::replaceColumn()
{
    QFETCH(QString, definition);
    QFETCH(QString, newName);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE Route(" + definition.toStdString() + ");"));
    QVERIFY(db.executeSQL("INSERT INTO Route VALUES(1, 'a'), (2, 'b');"));
    db.updateSchema();

    sqlb::Table table(*db.getTableByName(sqlb::ObjectIdentifier("main", "Route")));
    table.setName(newName.toStdString());
    QVERIFY2(db.alterTable(sqlb::ObjectIdentifier("main", "Route"), table, {{"name", QString()}, {QString(), "name"}}), qPrintable(db.lastError()));

    const std::string from = " FROM " + newName.toStdString();
    QCOMPARE(db.querySingleValueFromDb("SELECT count(*) || ',' || sum(id)" + from), QByteArray("2,3"));
    QCOMPARE(db.querySingleValueFromDb("SELECT count(name)" + from), QByteArray("0"));
}

void TestEditTableDialog::renameColumnOfGeneratedColumn_data()
{
    QTest::addColumn<QString>("definition");

    QTest::newRow("stored") << "a INTEGER, price INTEGER, total INTEGER GENERATED ALWAYS AS (price * 2) STORED";
    QTest::newRow("virtual") << "a INTEGER, price INTEGER, total INTEGER GENERATED ALWAYS AS (price * 2) VIRTUAL";
    QTest::newRow("stored, primary key") << "a INTEGER PRIMARY KEY, price INTEGER, total INTEGER GENERATED ALWAYS AS (price * 2) STORED";
}

// Renaming a column must not change the values of the generated columns which use it
void TestEditTableDialog::renameColumnOfGeneratedColumn()
{
    QFETCH(QString, definition);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    // An empty file is a valid empty database
    const QString dbFile = dir.filePath("test.db");
    QFile dbFileCreator(dbFile);
    QVERIFY(dbFileCreator.open(QIODevice::WriteOnly));
    dbFileCreator.close();

    DBBrowserDB db;
    QVERIFY(db.open(dbFile));
    QVERIFY(db.executeSQL("CREATE TABLE T(" + definition.toStdString() + ");"));
    QVERIFY(db.executeSQL("INSERT INTO T(a, price) VALUES(1, 10), (2, 20);"));
    db.updateSchema();

    EditTableDialog dialog(db, sqlb::ObjectIdentifier("main", "T"), false);
    QTreeWidget* fields = dialog.findChild<QTreeWidget*>("treeWidget");
    QVERIFY(fields);
    QCOMPARE(fields->topLevelItem(1)->text(0), QString("price"));
    fields->topLevelItem(1)->setText(0, "cost");
    QVERIFY(QMetaObject::invokeMethod(&dialog, "accept"));
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));

    QCOMPARE(db.querySingleValueFromDb("SELECT group_concat(cost || ':' || total) FROM T"), QByteArray("10:20,20:40"));
}
