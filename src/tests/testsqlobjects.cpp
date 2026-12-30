#include "testsqlobjects.h"
#include "../sql/ObjectIdentifier.h"
#include "../sql/sqlitetypes.h"

#include <QtTest/QtTest>

QTEST_APPLESS_MAIN(TestTable)
Q_DECLARE_METATYPE(std::string)

using namespace sqlb;

#if QT_VERSION < QT_VERSION_CHECK(5, 10, 0)
namespace QTest
{
template <typename T1, typename T2>
inline bool qCompare(const T1 &t1, const T2 &t2, const char *actual, const char *expected,
                     const char *file, int line)
{
    return compare_helper(t1 == t2, "Compared values are not the same",
                          toString(t1), toString(t2), actual, expected, file, line);
}
}
#endif

void TestTable::sqlOutput()
{
    Table tt("testtable");
    Field f("id", "integer");
    Field fkm("km", "integer", false, "", "km > 1000");
    tt.fields.push_back(f);
    tt.fields.emplace_back("car", "text");
    tt.fields.push_back(fkm);
    tt.addConstraint({f.name(), fkm.name()}, std::make_shared<PrimaryKeyConstraint>());

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"id\"\tinteger,\n"
                       "\t\"car\"\ttext,\n"
                       "\t\"km\"\tinteger CHECK(km > 1000),\n"
                       "\tPRIMARY KEY(\"id\",\"km\")\n"
                       ");");
}

void TestTable::sqlGraveAccentOutput()
{
    Table tt("testtable");
    Field f("id", "integer");
    Field fkm("km", "integer", false, "", "km > 1000");
    tt.fields.push_back(f);
    tt.fields.emplace_back("car", "text");
    tt.fields.push_back(fkm);
    tt.addConstraint({f.name(), fkm.name()}, std::make_shared<PrimaryKeyConstraint>());
    sqlb::setIdentifierQuoting(sqlb::GraveAccents);

    QCOMPARE(tt.sql(), "CREATE TABLE `testtable` (\n"
                       "\t`id`\tinteger,\n"
                       "\t`car`\ttext,\n"
                       "\t`km`\tinteger CHECK(km > 1000),\n"
                       "\tPRIMARY KEY(`id`,`km`)\n"
                       ");");

    sqlb::setIdentifierQuoting(sqlb::DoubleQuotes);
}


void TestTable::sqlSquareBracketsOutput()
{
    Table tt("testtable");
    Field f("id", "integer");
    Field fkm("km", "integer", false, "", "km > 1000");
    tt.fields.push_back(f);
    tt.fields.emplace_back("car", "text");
    tt.fields.push_back(fkm);
    tt.addConstraint({f.name(), fkm.name()}, std::make_shared<PrimaryKeyConstraint>());
    sqlb::setIdentifierQuoting(sqlb::SquareBrackets);

    QCOMPARE(tt.sql(), "CREATE TABLE [testtable] (\n"
                       "\t[id]\tinteger,\n"
                       "\t[car]\ttext,\n"
                       "\t[km]\tinteger CHECK(km > 1000),\n"
                       "\tPRIMARY KEY([id],[km])\n"
                       ");");

    sqlb::setIdentifierQuoting(sqlb::DoubleQuotes);
}

void TestTable::autoincrement()
{
    Table tt("testtable");
    Field f("id", "integer");
    Field fkm("km", "integer");
    tt.fields.push_back(f);
    tt.fields.emplace_back("car", "text");
    tt.fields.push_back(fkm);
    PrimaryKeyConstraint pk;
    pk.setAutoIncrement(true);
    tt.addConstraint({f.name()}, std::make_shared<PrimaryKeyConstraint>(pk));

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"id\"\tinteger,\n"
                       "\t\"car\"\ttext,\n"
                       "\t\"km\"\tinteger,\n"
                       "\tPRIMARY KEY(\"id\" AUTOINCREMENT)\n"
                       ");");
}

void TestTable::notnull()
{
    Table tt("testtable");
    Field f("id", "integer");
    Field fkm("km", "integer");
    tt.fields.push_back(f);
    tt.fields.emplace_back("car", "text", true);
    tt.fields.push_back(fkm);
    PrimaryKeyConstraint pk;
    pk.setAutoIncrement(true);
    tt.addConstraint({f.name()}, std::make_shared<PrimaryKeyConstraint>(pk));

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"id\"\tinteger,\n"
                       "\t\"car\"\ttext NOT NULL,\n"
                       "\t\"km\"\tinteger,\n"
                       "\tPRIMARY KEY(\"id\" AUTOINCREMENT)\n"
                       ");");
}

void TestTable::withoutRowid()
{
    Table tt("testtable");
    Field f("a", "integer");
    tt.fields.push_back(f);
    tt.fields.emplace_back("b", "integer");
    tt.setWithoutRowidTable(true);
    tt.addConstraint({f.name()}, std::make_shared<PrimaryKeyConstraint>());

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"a\"\tinteger,\n"
                       "\t\"b\"\tinteger,\n"
                       "\tPRIMARY KEY(\"a\")\n"
                       ") WITHOUT ROWID;");
}

void TestTable::strict()
{
    Table tt("testtable");
    tt.fields.emplace_back("a", "integer");
    tt.fields.emplace_back("b", "integer");
    tt.setStrict(true);

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"a\"\tinteger,\n"
                       "\t\"b\"\tinteger\n"
                       ") STRICT;");
}

void TestTable::strictAndWithoutRowid()
{
    Table tt("testtable");
    Field f("a", "integer");
    tt.fields.push_back(f);
    tt.fields.emplace_back("b", "integer");
    tt.setStrict(true);
    tt.setWithoutRowidTable(true);
    tt.addConstraint({f.name()}, std::make_shared<PrimaryKeyConstraint>());

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"a\"\tinteger,\n"
                       "\t\"b\"\tinteger,\n"
                       "\tPRIMARY KEY(\"a\")\n"
                       ") WITHOUT ROWID,STRICT;");
}

void TestTable::foreignKeys()
{
    Table tt("testtable");
    Field f("a", "integer");
    tt.fields.push_back(f);
    auto fk = std::make_shared<sqlb::ForeignKeyClause>("b", sqlb::StringVector{"c"});
    tt.addConstraint({f.name()}, fk);

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"a\"\tinteger,\n"
                       "\tFOREIGN KEY(\"a\") REFERENCES \"b\"(\"c\")\n"
                       ");");
}

void TestTable::addAndRemoveKeyInConstraint()
{
    Table tt("testtable");
    tt.fields.emplace_back("a", "integer");
    tt.fields.emplace_back("b", "integer");
    tt.fields.emplace_back("c", "integer");
    auto pk = std::make_shared<PrimaryKeyConstraint>();
    tt.addConstraint({std::string("a")}, pk);

    // Extending the key sorts the updated entry behind the old one. This used to loop forever.
    tt.addKeyToConstraint(pk, "b");
    tt.addKeyToConstraint(pk, "c");
    QCOMPARE(tt.primaryKeyColumns().size(), size_t(3));
    QCOMPARE(tt.indexConstraints().size(), size_t(1));
    QVERIFY(tt.sql().find("PRIMARY KEY(\"a\",\"b\",\"c\")") != std::string::npos);

    // Removing the first key column sorts the updated entry behind the old one, too
    tt.removeKeyFromConstraint(pk, "a");
    QCOMPARE(tt.primaryKeyColumns().size(), size_t(2));
    QCOMPARE(tt.indexConstraints().size(), size_t(1));
    QVERIFY(tt.sql().find("PRIMARY KEY(\"b\",\"c\")") != std::string::npos);

    // Removing the last remaining keys removes the constraint
    tt.removeKeyFromConstraint(pk, "b");
    tt.removeKeyFromConstraint(pk, "c");
    QVERIFY(!tt.primaryKey());
    QCOMPARE(tt.indexConstraints().size(), size_t(0));
}

void TestTable::renameKeyInForeignKeys()
{
    Table tt("testtable");
    tt.fields.emplace_back("a", "integer");
    tt.fields.emplace_back("b", "integer");
    tt.addConstraint(sqlb::StringVector{"a"}, std::make_shared<sqlb::ForeignKeyClause>("x", sqlb::StringVector{"id"}));
    tt.addConstraint(sqlb::StringVector{"a", "b"}, std::make_shared<sqlb::ForeignKeyClause>("y", sqlb::StringVector{"id", "id2"}));
    tt.addConstraint(sqlb::StringVector{"b"}, std::make_shared<sqlb::ForeignKeyClause>("z", sqlb::StringVector{"id"}));

    // The renamed entries are re-inserted behind the old ones, so none of the following entries may be skipped
    tt.renameKeyInAllConstraints("a", "c");

    QCOMPARE(tt.foreignKeys().size(), size_t(3));
    QVERIFY(tt.foreignKey({"c"}));
    QVERIFY(tt.foreignKey({"c", "b"}));
    QVERIFY(tt.foreignKey({"b"}));
    QVERIFY(!tt.foreignKey({"a"}));
    QVERIFY(!tt.foreignKey({"a", "b"}));

    // Renaming the last entry must not run past the end of the container
    tt.renameKeyInAllConstraints("b", "d");
    QCOMPARE(tt.foreignKeys().size(), size_t(3));
    QVERIFY(tt.foreignKey({"c", "d"}));
    QVERIFY(tt.foreignKey({"d"}));
    QVERIFY(!tt.foreignKey({"b"}));
}

void TestTable::uniqueConstraint()
{
    Table tt("testtable");
    Field f1("a", "integer");
    Field f2("b", "integer");
    Field f3("c", "integer");
    f1.setUnique(true);
    tt.fields.push_back(f1);
    tt.fields.push_back(f2);
    tt.fields.push_back(f3);
    tt.addConstraint({f2.name(), f3.name()}, std::make_shared<sqlb::UniqueConstraint>());

    QCOMPARE(tt.sql(), "CREATE TABLE \"testtable\" (\n"
                       "\t\"a\"\tinteger UNIQUE,\n"
                       "\t\"b\"\tinteger,\n"
                       "\t\"c\"\tinteger,\n"
                       "\tUNIQUE(\"b\",\"c\")\n"
                       ");");
}

void TestTable::parseSQL()
{
    std::string sSQL = "create TABLE hero (\n"
                       "\tid integer PRIMARY KEY AUTOINCREMENT,\n"
                       "\tname text NOT NULL DEFAULT 'xxxx',\n"
                       "\tinfo VARCHAR(255) CHECK (info == 'x')\n"
                       ");";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "hero");
    QCOMPARE(tab.rowidColumns(), sqlb::StringVector({"_rowid_"}));
    QCOMPARE(tab.fields.at(0).name(), "id");
    QCOMPARE(tab.fields.at(1).name(), "name");
    QCOMPARE(tab.fields.at(2).name(), "info");

    QCOMPARE(tab.fields.at(0).type(), "integer");
    QCOMPARE(tab.fields.at(1).type(), "text");
    QCOMPARE(tab.fields.at(2).type(), "VARCHAR(255)");

    auto pk = tab.primaryKey();
    auto pkColumns = tab.primaryKeyColumns();
    QVERIFY(pk->autoIncrement());
    QCOMPARE(pkColumns.size(), 1);
    QCOMPARE(pkColumns.at(0).name(), tab.fields.at(0).name());
    QVERIFY(tab.fields.at(1).notnull());
    QCOMPARE(tab.fields.at(1).defaultValue(), "'xxxx'");
    QCOMPARE(tab.fields.at(1).check(), "");
    QCOMPARE(tab.fields.at(2).check(), "\"info\" == 'x'");
}

void TestTable::parseSQLdefaultexpr()
{
    std::string sSQL = "CREATE TABLE chtest(\n"
                       "id integer primary key,\n"
                       "dumpytext text default('axa') CHECK(dumpytext == \"aa\"),\n"
                       "date datetime default CURRENT_TIMESTAMP,"
                       "zoi integer)";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "chtest");
    QCOMPARE(tab.fields.at(0).name(), "id");
    QCOMPARE(tab.fields.at(1).name(), "dumpytext");
    QCOMPARE(tab.fields.at(2).name(), "date");
    QCOMPARE(tab.fields.at(3).name(), "zoi");

    QCOMPARE(tab.fields.at(0).type(), "integer");
    QCOMPARE(tab.fields.at(1).type(), "text");
    QCOMPARE(tab.fields.at(2).type(), "datetime");
    QCOMPARE(tab.fields.at(3).type(), "integer");

    QCOMPARE(tab.fields.at(1).defaultValue(), "('axa')");
    QCOMPARE(tab.fields.at(1).check(), "\"dumpytext\" == \"aa\"");
    QCOMPARE(tab.fields.at(2).defaultValue(), "CURRENT_TIMESTAMP");
    QCOMPARE(tab.fields.at(2).check(), "");
    QCOMPARE(tab.fields.at(3).defaultValue(), "");
    QCOMPARE(tab.fields.at(3).check(), "");

    auto pk = tab.primaryKeyColumns();
    QCOMPARE(pk.size(), 1);
    QCOMPARE(pk.at(0).name(), tab.fields.at(0).name());
}

void TestTable::parseSQLMultiPk()
{
    std::string sSQL = "CREATE TABLE hero (\n"
                       "\tid1 integer,\n"
                       "\tid2 integer,\n"
                       "\tnonpkfield blob,\n"
                       "PRIMARY KEY(\"id1\",\"id2\")\n"
                       ");";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "hero");
    QCOMPARE(tab.fields.at(0).name(), "id1");
    QCOMPARE(tab.fields.at(1).name(), "id2");

    QCOMPARE(tab.fields.at(0).type(), "integer");
    QCOMPARE(tab.fields.at(1).type(), "integer");

    auto pk = tab.primaryKeyColumns();
    QCOMPARE(pk.size(), 2);
    QCOMPARE(pk.at(0).name(), tab.fields.at(0).name());
    QCOMPARE(pk.at(1).name(), tab.fields.at(1).name());
}

void TestTable::parseSQLSortOrderInConstraints()
{
    auto tab = Table::parseSQL("CREATE TABLE t(a TEXT, b TEXT, PRIMARY KEY(a, b COLLATE NOCASE DESC), UNIQUE(a ASC, b DESC));");
    QVERIFY(tab->fullyParsed());

    const std::string sql = tab->sql();
    QVERIFY(sql.find("PRIMARY KEY(\"a\",\"b\" COLLATE NOCASE DESC)") != std::string::npos);
    QVERIFY(sql.find("UNIQUE(\"a\" ASC,\"b\" DESC)") != std::string::npos);
}

void TestTable::parseSQLForeignKey()
{
    std::string sSQL = "CREATE TABLE grammar_test(id, test, FOREIGN KEY(test) REFERENCES other_table);";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "grammar_test");
    QCOMPARE(tab.fields.at(0).name(), "id");
    QCOMPARE(tab.fields.at(1).name(), "test");
}

void TestTable::parseSQLSingleQuotes()
{
    std::string sSQL = "CREATE TABLE 'test'('id','test');";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "test");
    QCOMPARE(tab.fields.at(0).name(), "id");
    QCOMPARE(tab.fields.at(1).name(), "test");
}

void TestTable::parseSQLSquareBrackets()
{
    std::string sSQL = "CREATE TABLE [test]([id],[test]);";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "test");
    QCOMPARE(tab.fields.at(0).name(), "id");
    QCOMPARE(tab.fields.at(1).name(), "test");
}


void TestTable::parseSQLKeywordInIdentifier()
{
    std::string sSQL = "CREATE TABLE deffered(key integer primary key, if text);";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "deffered");
    QCOMPARE(tab.fields.at(0).name(), "key");
    QCOMPARE(tab.fields.at(1).name(), "if");
}


void TestTable::parseSQLSomeKeywordsInIdentifier()
{
    std::string sSQL = "CREATE TABLE \"Average Number of Volunteers by Area of Work\" ("
                       "`Area of Work`	TEXT,"
                       "`Average Number of Volunteers`	INTEGER);";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "Average Number of Volunteers by Area of Work");
    QCOMPARE(tab.fields.at(0).name(), "Area of Work");
    QCOMPARE(tab.fields.at(1).name(), "Average Number of Volunteers");
}

void TestTable::parseSQLWithoutRowid()
{
    std::string sSQL = "CREATE TABLE test(a integer primary key, b integer) WITHOUT ROWID;";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.primaryKeyColumns().at(0).name(), "a");
    QCOMPARE(tab.rowidColumns(), sqlb::StringVector({"a"}));
    QCOMPARE(tab.withoutRowidTable(), true);
    QCOMPARE(tab.isStrict(), false);
}

void TestTable::parseSQLStrictTable()
{
    Table tab(*Table::parseSQL("CREATE TABLE test(a integer, b any) STRICT"));

    QCOMPARE(tab.name(), "test");
    QCOMPARE(tab.fields.at(0).name(), "a");
    QCOMPARE(tab.fields.at(1).name(), "b");
    QCOMPARE(tab.isStrict(), true);
    QCOMPARE(tab.withoutRowidTable(), false);
}

void TestTable::parseSQLStrictAndWithoutRowidTable()
{
    Table tab(*Table::parseSQL("CREATE TABLE test(a integer, b any) STRICT, WITHOUT ROWID"));

    QCOMPARE(tab.name(), "test");
    QCOMPARE(tab.fields.at(0).name(), "a");
    QCOMPARE(tab.fields.at(1).name(), "b");
    QCOMPARE(tab.isStrict(), true);
    QCOMPARE(tab.withoutRowidTable(), true);
}

void TestTable::parseNonASCIIChars()
{
    std::string sSQL = "CREATE TABLE `lösung` ("
                       "`Fieldöäüß`	INTEGER,"
                       "PRIMARY KEY(`Fieldöäüß`)"
                       ");";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "lösung");
    QCOMPARE(tab.fields.at(0).name(), "Fieldöäüß");
}

void TestTable::parseNonASCIICharsEs()
{
    std::string sSQL = "CREATE TABLE \"Cigüeñas de Alcalá\" ("
                       "\"Field áéíóúÁÉÍÓÚñÑçÇ\"	INTEGER,"
                       "PRIMARY KEY(\"Field áéíóúÁÉÍÓÚñÑçÇ\")"
                       ");";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.name(), "Cigüeñas de Alcalá");
    QCOMPARE(tab.fields.at(0).name(), "Field áéíóúÁÉÍÓÚñÑçÇ");
}

void TestTable::parseSQLEscapedQuotes()
{
    std::string sSql = "CREATE TABLE double_quotes(a text default 'a''a');";

    Table tab(*Table::parseSQL(sSql));

    QCOMPARE(tab.name(), "double_quotes");
    QCOMPARE(tab.fields.at(0).name(), "a");
    QCOMPARE(tab.fields.at(0).defaultValue(), "'a''a'");
}

void TestTable::parseSQLMultiLineQuotedStrings()
{
    // SQLite allows line breaks inside string literals and quoted identifiers
    std::string sql = "CREATE TABLE \"multi\nline\"(\n"
                      "\t\"a\nb\" text DEFAULT 'first line\nsecond line',\n"
                      "\t[c\nd] text CHECK([c\nd] <> 'x\ny'),\n"
                      "\t`e\nf` text DEFAULT \"g\nh\"\n"
                      ");";

    Table tab(*Table::parseSQL(sql));

    QVERIFY(tab.fullyParsed());
    QCOMPARE(tab.name(), "multi\nline");
    QCOMPARE(tab.fields.size(), 3);
    QCOMPARE(tab.fields.at(0).name(), "a\nb");
    QCOMPARE(tab.fields.at(0).defaultValue(), "'first line\nsecond line'");
    QCOMPARE(tab.fields.at(1).name(), "c\nd");
    QCOMPARE(tab.fields.at(1).check(), "\"c\nd\" <> 'x\ny'");
    QCOMPARE(tab.fields.at(2).name(), "e\nf");
    QCOMPARE(tab.fields.at(2).defaultValue(), "'g\nh'");
}

void TestTable::parseSQLMultiLineQuotedStringsCRLF()
{
    // Same with Windows line breaks. The schema SQL is passed to the parser as is,
    // so the \r must be kept inside quoted names and strings
    std::string sql = "CREATE TABLE \"multi\r\nline\"(\r\n"
                      "\t\"a\r\nb\" text DEFAULT 'first line\r\nsecond line',\r\n"
                      "\t[c\r\nd] text CHECK([c\r\nd] <> 'x\r\ny'),\r\n"
                      "\t`e\r\nf` text DEFAULT \"g\r\nh\"\r\n"
                      ");";
    Table tab(*Table::parseSQL(sql));
    QVERIFY(tab.fullyParsed());
    QCOMPARE(tab.name(), "multi\r\nline");
    QCOMPARE(tab.fields.size(), 3);
    QCOMPARE(tab.fields.at(0).name(), "a\r\nb");
    QCOMPARE(tab.fields.at(0).defaultValue(), "'first line\r\nsecond line'");
    QCOMPARE(tab.fields.at(1).name(), "c\r\nd");
    QCOMPARE(tab.fields.at(1).check(), "\"c\r\nd\" <> 'x\r\ny'");
    QCOMPARE(tab.fields.at(2).name(), "e\r\nf");
    QCOMPARE(tab.fields.at(2).defaultValue(), "'g\r\nh'");
}

void TestTable::parseSQLForeignKeys()
{
    std::string sql = "CREATE TABLE foreign_key_test(a int, b int, foreign key (a) references x, foreign key (b) references w(y,z) on delete set null);";

    Table tab(*Table::parseSQL(sql));

    QCOMPARE(tab.name(), "foreign_key_test");
    QCOMPARE(tab.fields.at(0).name(), "a");
    QCOMPARE(tab.fields.at(0).type(), "int");
    QCOMPARE(tab.foreignKey({tab.fields.at(0).name()})->table(), "x");
    QCOMPARE(tab.fields.at(1).name(), "b");
    QCOMPARE(tab.fields.at(1).type(), "int");
    QCOMPARE(tab.foreignKey({tab.fields.at(1).name()})->toString(), "\"w\"(\"y\",\"z\") on delete set null");
}

void TestTable::parseSQLForeignKeyNotNull()
{
    std::string sql = "CREATE TABLE foreign_key_test(\n"
                      "\ta int REFERENCES x(id) NOT NULL,\n"
                      "\tb int REFERENCES x(id) ON DELETE CASCADE NOT NULL UNIQUE,\n"
                      "\tc REFERENCES x(id) NOT NULL ON CONFLICT ROLLBACK,\n"
                      "\td int REFERENCES x(id) NOT DEFERRABLE,\n"
                      "\te int REFERENCES x(id) ON DELETE CASCADE NOT DEFERRABLE INITIALLY DEFERRED\n"
                      ");";

    Table tab(*Table::parseSQL(sql));

    QVERIFY(tab.fullyParsed());
    QCOMPARE(tab.fields.size(), 5);

    QVERIFY(tab.fields.at(0).notnull());
    QCOMPARE(tab.foreignKey({"a"})->toString(), "\"x\"(\"id\")");
    QVERIFY(tab.fields.at(1).notnull());
    QVERIFY(tab.fields.at(1).unique());
    QCOMPARE(tab.foreignKey({"b"})->toString(), "\"x\"(\"id\") ON DELETE CASCADE");
    QVERIFY(tab.fields.at(2).notnull());
    QCOMPARE(tab.foreignKey({"c"})->toString(), "\"x\"(\"id\")");

    QVERIFY(!tab.fields.at(3).notnull());
    QCOMPARE(tab.foreignKey({"d"})->toString(), "\"x\"(\"id\") NOT DEFERRABLE");
    QVERIFY(!tab.fields.at(4).notnull());
    QCOMPARE(tab.foreignKey({"e"})->toString(), "\"x\"(\"id\") ON DELETE CASCADE NOT DEFERRABLE INITIALLY DEFERRED");
}

void TestTable::parseSQLCheckConstraint()
{
    std::string sql = "CREATE TABLE a (\"b\" text CHECK(\"b\"='A' or \"b\"='B'));";

    Table tab(*Table::parseSQL(sql));

    QCOMPARE(tab.name(), "a");
    QCOMPARE(tab.fields.at(0).name(), "b");
    QCOMPARE(tab.fields.at(0).type(), "text");
    QCOMPARE(tab.fields.at(0).check(), "\"b\" = 'A' OR \"b\" = 'B'");
}

void TestTable::parseSQLMultipleCheckConstraints()
{
    auto tab = Table::parseSQL("CREATE TABLE t(a INTEGER CHECK(a > 0) CONSTRAINT small CHECK(a < 10), b TEXT CHECK(b <> '') NOT NULL CHECK(b <> 'x'), CHECK(a <> 5));");
    QVERIFY(tab->fullyParsed());

    // Only the first check constraint is stored in the column. The other ones must not get lost
    QCOMPARE(tab->fields.at(0).check(), "\"a\" > 0");
    QCOMPARE(tab->fields.at(1).check(), "\"b\" <> ''");
    QVERIFY(tab->fields.at(1).notnull());

    const auto checks = tab->checkConstraints();
    QCOMPARE(checks.size(), static_cast<size_t>(3));
    QCOMPARE(checks.at(0)->expression(), "\"a\" < 10");
    QCOMPARE(checks.at(0)->name(), "small");
    QCOMPARE(checks.at(1)->expression(), "\"b\" <> 'x'");
    QCOMPARE(checks.at(2)->expression(), "\"a\" <> 5");
}

void TestTable::renameColumnInCheckConstraints()
{
    // Renaming a column must also update column names referenced in column and table CHECK constraints
    std::string sql = "CREATE TABLE t (a INTEGER CHECK(a > 0), b INTEGER CHECK(\"b\" < 10 AND b <> a), c TEXT, CONSTRAINT cc CHECK(a < b AND length(c) > 1), CHECK(c <> 'a' AND [a] <> `a` + 1));";

    Table orig(*Table::parseSQL(sql));
    Table tab(orig);
    tab.fields.at(0).setName("x");
    tab.renameKeyInAllConstraints("a", "x");

    QCOMPARE(tab.fields.at(0).check(), "\"x\" > 0");
    QCOMPARE(tab.fields.at(1).check(), "\"b\" < 10 AND \"b\" <> \"x\"");
    QCOMPARE(tab.fields.at(2).check(), "");
    QCOMPARE(tab.checkConstraints().size(), static_cast<size_t>(2));
    QCOMPARE(tab.checkConstraints().at(0)->expression(), "\"x\" < \"b\" AND length(\"c\") > 1");
    QCOMPARE(tab.checkConstraints().at(0)->name(), "cc");
    // String literals must be left alone, other quoting styles of the identifier are handled
    QCOMPARE(tab.checkConstraints().at(1)->expression(), "\"c\" <> 'a' AND \"x\" <> \"x\" + 1");

    // Functions, columns with other names and string literals must not be touched
    Table tab2(*Table::parseSQL("CREATE TABLE t2 (abs INTEGER, c INTEGER CHECK(abs(abs) > 0 AND c > 1), CHECK(c IN ('abs', 'c')));"));
    tab2.fields.at(0).setName("y");
    tab2.renameKeyInAllConstraints("abs", "y");
    QCOMPARE(tab2.fields.at(1).check(), "abs(\"y\") > 0 AND \"c\" > 1");
    QCOMPARE(tab2.checkConstraints().at(0)->expression(), "\"c\" IN ('abs', 'c')");

    // The new name needs quoting
    Table tab3(*Table::parseSQL("CREATE TABLE t3 (a INTEGER CHECK(a > 0));"));
    tab3.fields.at(0).setName("my col");
    tab3.renameKeyInAllConstraints("a", "my col");
    QCOMPARE(tab3.fields.at(0).check(), "\"my col\" > 0");

    // The generated SQL must be parseable again and reflect the new name
    Table tab4(*Table::parseSQL(tab.sql()));
    QCOMPARE(tab4.fields.at(0).check(), "\"x\" > 0");

    Table tab5(*Table::parseSQL("CREATE TABLE t5(\"start\" INT, \"end\" INT, \"like\" TEXT, \"null\" INT, \"text\" TEXT, nocase TEXT, "
                                "CHECK(CASE WHEN \"start\" < \"end\" THEN 1 ELSE 0 END), "
                                "CHECK(\"like\" LIKE 'a%' AND \"null\" IS NOT NULL AND CAST(\"start\" AS TEXT) <> '' AND nocase = 'A' COLLATE nocase));"));
    tab5.fields.at(1).setName("finish");
    tab5.renameKeyInAllConstraints("end", "finish");
    QCOMPARE(tab5.checkConstraints().at(0)->expression(), "CASE WHEN \"start\" < \"finish\" THEN 1 ELSE 0 END");
    tab5.renameKeyInAllConstraints("like", "l");
    tab5.renameKeyInAllConstraints("null", "n");
    tab5.renameKeyInAllConstraints("text", "body");
    tab5.renameKeyInAllConstraints("nocase", "q");
    QCOMPARE(tab5.checkConstraints().at(1)->expression(),
             "\"l\" LIKE 'a%' AND \"n\" IS NOT NULL AND CAST(\"start\" AS TEXT) <> '' AND \"q\" = 'A' COLLATE nocase");

    Table tab6(*Table::parseSQL("CREATE TABLE a(a INT, b INT);"));
    tab6.fields.at(0).setCheck("a > 0 AND a.a < 5 AND abs(a) AND CAST(b AS a) AND b COLLATE a AND :a = a /* a */ AND x'0a' <> a AND [A] <> \"a\"");
    tab6.fields.at(0).setName("x");
    tab6.renameKeyInAllConstraints("a", "x");
    QCOMPARE(tab6.fields.at(0).check(), "\"x\" > 0 AND a.\"x\" < 5 AND abs(\"x\") AND CAST(b AS a) AND b COLLATE a AND :a = \"x\" /* a */ AND x'0a' <> \"x\" AND [x] <> \"x\"");

    Table tab7(*Table::parseSQL("CREATE TABLE t7(a INTEGER CONSTRAINT ck_a CHECK(a > 0), b INTEGER);"));
    Table tab7b(tab7);
    tab7b.fields.at(1).setName("y");
    tab7b.renameKeyInAllConstraints("b", "y");
    QCOMPARE(tab7b.fields.at(0).checkConstraint()->name(), "ck_a");
    QVERIFY(tab7b.sql().find("CONSTRAINT \"ck_a\" CHECK(\"a\" > 0)") != std::string::npos);
    tab7.fields.at(0).setName("x");
    tab7.renameKeyInAllConstraints("a", "x");
    QCOMPARE(tab7.fields.at(0).checkConstraint()->name(), "ck_a");
    QCOMPARE(tab7.fields.at(0).check(), "\"x\" > 0");

    // Generated columns reference other columns, too
    Table tab8(*Table::parseSQL("CREATE TABLE t8(a INTEGER, b INTEGER, c INTEGER GENERATED ALWAYS AS (a * 2 + b) STORED);"));
    Table tab8b(tab8);
    tab8b.fields.at(0).setName("x");
    tab8b.renameKeyInAllConstraints("a", "x");
    QCOMPARE(tab8b.fields.at(2).generated()->expression(), "\"x\" * 2 + \"b\"");
    QCOMPARE(tab8b.fields.at(2).generated()->storage(), "STORED");
    QCOMPARE(tab8.fields.at(2).generated()->expression(), "\"a\" * 2 + \"b\"");

    // The original table, which shares data with the copy, must not have been modified
    QCOMPARE(orig.fields.at(0).check(), "\"a\" > 0");
    QCOMPARE(orig.checkConstraints().at(0)->expression(), "\"a\" < \"b\" AND length(\"c\") > 1");
}

void TestTable::parseDefaultValues()
{
    std::string sql = "CREATE TABLE test(a int DEFAULT 0, b int DEFAULT -1, c text DEFAULT 'hello', d text DEFAULT '0');";

    Table tab(*Table::parseSQL(sql));

    QCOMPARE(tab.name(), "test");
    QCOMPARE(tab.fields.at(0).name(), "a");
    QCOMPARE(tab.fields.at(0).type(), "int");
    QCOMPARE(tab.fields.at(0).defaultValue(), "0");
    QCOMPARE(tab.fields.at(1).name(), "b");
    QCOMPARE(tab.fields.at(1).type(), "int");
    QCOMPARE(tab.fields.at(1).defaultValue(), "-1");
    QCOMPARE(tab.fields.at(2).name(), "c");
    QCOMPARE(tab.fields.at(2).type(), "text");
    QCOMPARE(tab.fields.at(2).defaultValue(), "'hello'");
    QCOMPARE(tab.fields.at(3).name(), "d");
    QCOMPARE(tab.fields.at(3).type(), "text");
    QCOMPARE(tab.fields.at(3).defaultValue(), "'0'");
}

void TestTable::parseDoubleQuotedDefaultValues()
{
    std::string sql = "CREATE TABLE test(a text DEFAULT \"0000-00-00T00:00:00.000\", b text DEFAULT \"He's said \"\"hi\"\"\", c text DEFAULT \"\", d text DEFAULT foo);";

    Table tab(*Table::parseSQL(sql));

    // Double-quoted defaults are string literals and must be written out quoted again
    QCOMPARE(tab.fields.at(0).defaultValue(), "'0000-00-00T00:00:00.000'");
    QCOMPARE(tab.fields.at(1).defaultValue(), "'He''s said \"hi\"'");
    QCOMPARE(tab.fields.at(2).defaultValue(), "''");
    // Bare identifiers are left as they are
    QCOMPARE(tab.fields.at(3).defaultValue(), "foo");

    // The generated SQL must be parseable again and yield the same defaults
    Table tab2(*Table::parseSQL(tab.sql()));
    QCOMPARE(tab2.fields.at(0).defaultValue(), "'0000-00-00T00:00:00.000'");
    QCOMPARE(tab2.fields.at(1).defaultValue(), "'He''s said \"hi\"'");
    QCOMPARE(tab2.fields.at(2).defaultValue(), "''");
    QCOMPARE(tab2.fields.at(3).defaultValue(), "foo");
}

void TestTable::createTableWithIn()
{
    std::string sSQL = "CREATE TABLE not_working("
                       "_id PRIMARY KEY NOT NULL,"
                       "value NVARCHAR(5) CHECK (value IN ('a', 'b', 'c'))"
                       ");";

    Table tab(*Table::parseSQL(sSQL));
    QCOMPARE(tab.name(), "not_working");

    QCOMPARE(tab.fields.at(1).check(), "\"value\" IN ('a', 'b', 'c')");
}

void TestTable::createTableWithNotLikeConstraint()
{
    std::string sSQL = "CREATE TABLE hopefully_working(\n"
                       "value TEXT CHECK(value NOT LIKE 'prefix%'),\n"
                       "value2 TEXT CHECK(value2 NOT MATCH 'prefix%'),\n"
                       "value3 TEXT CHECK(value3 NOT REGEXP 'prefix%'),\n"
                       "value4 TEXT CHECK(value4 NOT GLOB 'prefix%'),\n"
                       "value5 INTEGER CHECK(value5 BETWEEN 1+4 AND 100 OR 200),\n"
                       "value6 INTEGER CHECK(value6 NOT BETWEEN 1 AND 100)\n"
                       ");";

    Table tab(*Table::parseSQL(sSQL));
    QCOMPARE(tab.name(), "hopefully_working");

    QCOMPARE(tab.fields.at(0).check(), "\"value\" NOT LIKE 'prefix%'");
    QCOMPARE(tab.fields.at(1).check(), "\"value2\" NOT MATCH 'prefix%'");
    QCOMPARE(tab.fields.at(2).check(), "\"value3\" NOT REGEXP 'prefix%'");
    QCOMPARE(tab.fields.at(3).check(), "\"value4\" NOT GLOB 'prefix%'");
    QCOMPARE(tab.fields.at(4).check(), "\"value5\" BETWEEN 1 + 4 AND 100 OR 200");
    QCOMPARE(tab.fields.at(5).check(), "\"value6\" NOT BETWEEN 1 AND 100");
}

void TestTable::createTableWithNotLikeEscapeConstraint()
{
    std::string sSQL = "CREATE TABLE t(\n"
                       "a TEXT CHECK(a NOT LIKE '10!%' ESCAPE '!'),\n"
                       "b TEXT CHECK(b NOT GLOB 'x' ESCAPE '!'),\n"
                       "c TEXT CHECK(c NOT MATCH 'x' ESCAPE '!'),\n"
                       "d TEXT CHECK(d NOT REGEXP 'x' ESCAPE '!')\n"
                       ");";

    Table tab(*Table::parseSQL(sSQL));

    QCOMPARE(tab.fields.at(0).check(), "\"a\" NOT LIKE '10!%' ESCAPE '!'");
    QCOMPARE(tab.fields.at(1).check(), "\"b\" NOT GLOB 'x' ESCAPE '!'");
    QCOMPARE(tab.fields.at(2).check(), "\"c\" NOT MATCH 'x' ESCAPE '!'");
    QCOMPARE(tab.fields.at(3).check(), "\"d\" NOT REGEXP 'x' ESCAPE '!'");
}

void TestTable::rowValues()
{
    std::string sql = "CREATE TABLE test(\n"
                      "a INTEGER,\n"
                      "b INTEGER,\n"
                      "CHECK((a, b) = (1, 2))\n"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    auto c = tab.checkConstraints();
    QCOMPARE(c.size(), 1);
    QCOMPARE(c.at(0)->expression(), "(\"a\", \"b\") = (1, 2)");
}

void TestTable::complexExpressions()
{
    std::string sql = "CREATE TABLE test(\n"
                      "a INTEGER CHECK((a > 0)),\n"
                      "b INTEGER CHECK((b > 0 and b > 1)),\n"
                      "c INTEGER CHECK((c = -1) or (c > 0 and c > 1) or (c = 0)),\n"
                      "d INTEGER CHECK((((d > 0))))\n"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    QCOMPARE(tab.fields.at(0).check(), "(\"a\" > 0)");
    QCOMPARE(tab.fields.at(1).check(), "(\"b\" > 0 AND \"b\" > 1)");
    QCOMPARE(tab.fields.at(2).check(), "(\"c\" = -1) OR (\"c\" > 0 AND \"c\" > 1) OR (\"c\" = 0)");
    QCOMPARE(tab.fields.at(3).check(), "(((\"d\" > 0)))");
}

void TestTable::datetimeExpression()
{
    std::string sql = "CREATE TABLE test(\n"
                      "entry INTEGER DEFAULT (DATETIME(CURRENT_TIMESTAMP, 'LOCALTIME'))\n"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    QCOMPARE(tab.fields.at(0).name(), "entry");
    QCOMPARE(tab.fields.at(0).type(), "INTEGER");
    QCOMPARE(tab.fields.at(0).defaultValue(), "(DATETIME(CURRENT_TIMESTAMP, 'LOCALTIME'))");
}

void TestTable::extraParentheses()
{
    std::string sql = "CREATE TABLE test(\n"
                      "xy INTEGER DEFAULT (1 + (5) - 4)\n"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    QCOMPARE(tab.fields.at(0).name(), "xy");
    QCOMPARE(tab.fields.at(0).type(), "INTEGER");
    QCOMPARE(tab.fields.at(0).defaultValue(), "(1 + (5) - 4)");
}

void TestTable::moduloOperator()
{
    std::string sql = "CREATE TABLE test(\n"
                      "xy INTEGER DEFAULT (7 % 2)\n"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    QCOMPARE(tab.fields.at(0).name(), "xy");
    QCOMPARE(tab.fields.at(0).type(), "INTEGER");
    QCOMPARE(tab.fields.at(0).defaultValue(), "(7 % 2)");
}

void TestTable::doubleNegation()
{
    // Without the space the rest of the line would be a comment
    Table tab(*Table::parseSQL("CREATE TABLE t(a INTEGER CHECK(- -a > 1 - -1), b INTEGER DEFAULT (-(-5)));"));

    QCOMPARE(tab.fields.at(0).check(), "- -\"a\" > 1 - -1");
    QCOMPARE(tab.fields.at(1).defaultValue(), "(-(-5))");
}

void TestTable::jsonOperators()
{
    auto tab = Table::parseSQL("CREATE TABLE t(data TEXT CHECK(data->>'$.id' > 0), title TEXT GENERATED ALWAYS AS (data -> 'a' ->> 'title' || '!') VIRTUAL);");
    QVERIFY(tab->fullyParsed());

    QCOMPARE(tab->fields.at(0).check(), "\"data\" ->> '$.id' > 0");
    QCOMPARE(tab->fields.at(1).type(), "TEXT");
    QCOMPARE(tab->fields.at(1).generated()->expression(), "\"data\" -> 'a' ->> 'title' || '!'");

    auto index = Index::parseSQL("CREATE INDEX i ON t(data->>'$.title' DESC, title) WHERE data->'$.x' IS NOT NULL;");
    QVERIFY(index->fullyParsed());
    QCOMPARE(index->fields.at(0).name(), "\"data\" ->> '$.title'");
    QCOMPARE(index->fields.at(0).order(), "DESC");
    QCOMPARE(index->whereExpr(), "\"data\" -> '$.x' IS NOT NULL");
}

void TestTable::keywordsAsFunctionNames()
{
    auto tab = Table::parseSQL("CREATE TABLE t(a TEXT CHECK(like('x%', a) OR NOT glob('y*', a)), b TEXT AS (replace(a, '-', '')), c AS (if(a, 1, 2)), CHECK(a NOT LIKE ('z')));");
    QVERIFY(tab->fullyParsed());

    QCOMPARE(tab->fields.at(0).check(), "like('x%', \"a\") OR NOT glob('y*', \"a\")");
    QCOMPARE(tab->fields.at(1).generated()->expression(), "replace(\"a\", '-', '')");
    QCOMPARE(tab->fields.at(2).generated()->expression(), "if(\"a\", 1, 2)");
    QCOMPARE(tab->checkConstraints().at(0)->expression(), "\"a\" NOT LIKE ('z')");
}

void TestTable::generatedColumnTypes()
{
    // The GENERATED ALWAYS must not become a part of the data type, no matter how it is written
    auto tab = Table::parseSQL("create table t(a int, b text generated always as (a), c Generated Always as (a) stored, d varchar(5) GENERATED ALWAYS AS (a));");
    QVERIFY(tab->fullyParsed());

    QCOMPARE(tab->fields.at(1).type(), "text");
    QCOMPARE(tab->fields.at(2).type(), "");
    QCOMPARE(tab->fields.at(3).type(), "varchar(5)");
    QCOMPARE(tab->sql(), "CREATE TABLE \"t\" (\n"
                         "\t\"a\"\tint,\n"
                         "\t\"b\"\ttext GENERATED ALWAYS AS (\"a\") VIRTUAL,\n"
                         "\t\"c\"\t GENERATED ALWAYS AS (\"a\") STORED,\n"
                         "\t\"d\"\tvarchar(5) GENERATED ALWAYS AS (\"a\") VIRTUAL\n"
                         ");");
}

void TestTable::complexExpression()
{
    std::string sql = "CREATE TABLE test(\n"
                      "uuid INTEGER DEFAULT (hex(randomblob(4))||'-'||hex(randomblob(2))||'-'||'4'||substr(hex(randomblob(2)),2)||'-'||substr('AB89',1+(abs(random())%4),1)||substr(hex(randomblob(2)),2)||'-'||hex(randomblob(6))),\n"
                      "a INTEGER,\n"
                      "b INTEGER,\n"
                      "CHECK((a = 'S' AND b IS NOT NULL) OR (a IN ('A', 'P')))"
                      ");";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "test");

    QCOMPARE(tab.fields.at(0).name(), "uuid");
    QCOMPARE(tab.fields.at(0).type(), "INTEGER");
    QCOMPARE(tab.fields.at(0).defaultValue(), "(hex(randomblob(4)) || '-' || hex(randomblob(2)) || '-' || '4' || substr(hex(randomblob(2)), 2) || '-' || substr('AB89', 1 + (abs(random()) % 4), 1) || substr(hex(randomblob(2)), 2) || '-' || hex(randomblob(6)))");

    auto c = tab.checkConstraints();
    QCOMPARE(c.size(), 1);
    QCOMPARE(c.at(0)->expression(), "(\"a\" = 'S' AND \"b\" IS NOT NULL) OR (\"a\" IN ('A', 'P'))");
}

void TestTable::caseExpressions()
{
    std::string sql = "CREATE TABLE test("
                      "status INTEGER,"
                      "name TEXT GENERATED ALWAYS AS (CASE status WHEN 0 THEN 'new' WHEN 1 THEN 'open' ELSE 'closed' END),"
                      "CHECK(CASE WHEN status IS NULL THEN 0 WHEN abs(status) < 3 THEN 1 WHEN (status = 5) THEN 1 END)"
                      ");";

    auto tab = Table::parseSQL(sql);
    QVERIFY(tab->fullyParsed());
    QCOMPARE(tab->fields.at(1).generated()->expression(), "CASE \"status\" WHEN 0 THEN 'new' WHEN 1 THEN 'open' ELSE 'closed' END");
    QCOMPARE(tab->checkConstraints().at(0)->expression(),
             "CASE WHEN \"status\" IS NULL THEN 0 WHEN abs(\"status\") < 3 THEN 1 WHEN (\"status\" = 5) THEN 1 END");

    // The generated SQL must be parseable again
    auto tab2 = Table::parseSQL(tab->sql());
    QVERIFY(tab2->fullyParsed());
    QCOMPARE(tab2->sql(), tab->sql());
}

void TestTable::parseIdentifierWithDollar()
{
    std::string sql = "CREATE TABLE te$st(te$st$ INTEGER);";

    Table tab(*Table::parseSQL(sql));
    QCOMPARE(tab.name(), "te$st");

    QCOMPARE(tab.fields.at(0).name(), "te$st$");
    QCOMPARE(tab.fields.at(0).type(), "INTEGER");
}

void TestTable::onConflictAccessors()
{
    TablePtr tab = Table::parseSQL("CREATE TABLE t(a INTEGER, b TEXT, c TEXT, PRIMARY KEY(a) ON CONFLICT replace, UNIQUE(b) ON CONFLICT Fail, UNIQUE(c))");
    QVERIFY(tab->fullyParsed());

    // The conflict action of the primary key and of the unique constraints is available through the model, case insensitive
    QVERIFY(tab->primaryKey());
    QCOMPARE(QString::fromStdString(tab->primaryKey()->conflictAction()).toUpper(), QString("REPLACE"));

    const auto constraints = tab->indexConstraints();
    QCOMPARE(constraints.size(), size_t(3));
    for(const auto& it : constraints)
    {
        if(it.second->isPrimaryKey())
            continue;
        if(it.first.front().name() == "b")
            QCOMPARE(QString::fromStdString(it.second->conflictAction()).toUpper(), QString("FAIL"));
        else
            QVERIFY(it.second->conflictAction().empty());       // No ON CONFLICT clause means no conflict action
    }
}

void TestTable::onConflictRoundTrip()
{
    QFETCH(std::string, sql);
    QFETCH(std::string, expected);

    // Parsing a table definition with ON CONFLICT clauses must not lose them when writing the table out again
    TablePtr parsed = Table::parseSQL(sql);
    QVERIFY(parsed->fullyParsed());
    QCOMPARE(QString::fromStdString(parsed->sql()), QString::fromStdString(expected));

    // The same goes for a copy of the table which is what the Edit Table dialog works on
    Table copy(*parsed);
    QCOMPARE(QString::fromStdString(copy.sql()), QString::fromStdString(expected));

    // And the output must be parseable again and describe the same table
    TablePtr reparsed = Table::parseSQL(parsed->sql());
    QVERIFY(reparsed->fullyParsed());
    QCOMPARE(QString::fromStdString(reparsed->sql()), QString::fromStdString(expected));
}

void TestTable::onConflictRoundTrip_data()
{
    QTest::addColumn<std::string>("sql");
    QTest::addColumn<std::string>("expected");

    // Column constraints. Primary keys are converted to table constraints when parsing.
    QTest::newRow("column constraints")
        << std::string("CREATE TABLE t(a INTEGER PRIMARY KEY ON CONFLICT REPLACE, b TEXT NOT NULL ON CONFLICT IGNORE, c TEXT UNIQUE ON CONFLICT FAIL)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\t\"b\"\tTEXT NOT NULL ON CONFLICT IGNORE,\n"
                       "\t\"c\"\tTEXT UNIQUE ON CONFLICT FAIL,\n"
                       "\tPRIMARY KEY(\"a\") ON CONFLICT REPLACE\n"
                       ");");

    // Table constraints
    QTest::newRow("table constraints")
        << std::string("CREATE TABLE t(a INTEGER, b TEXT, c TEXT, PRIMARY KEY(a) ON CONFLICT ROLLBACK, UNIQUE(b) ON CONFLICT ABORT, UNIQUE(b, c) ON CONFLICT REPLACE)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\t\"b\"\tTEXT,\n"
                       "\t\"c\"\tTEXT,\n"
                       "\tPRIMARY KEY(\"a\") ON CONFLICT ROLLBACK,\n"
                       "\tUNIQUE(\"b\") ON CONFLICT ABORT,\n"
                       "\tUNIQUE(\"b\",\"c\") ON CONFLICT REPLACE\n"
                       ");");

    QTest::newRow("named constraints")
        << std::string("CREATE TABLE t(a INTEGER CONSTRAINT nn NOT NULL ON CONFLICT FAIL, b TEXT CONSTRAINT u UNIQUE ON CONFLICT IGNORE, CONSTRAINT pk PRIMARY KEY(a, b) ON CONFLICT REPLACE)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER CONSTRAINT \"nn\" NOT NULL ON CONFLICT FAIL,\n"
                       "\t\"b\"\tTEXT CONSTRAINT \"u\" UNIQUE ON CONFLICT IGNORE,\n"
                       "\tCONSTRAINT \"pk\" PRIMARY KEY(\"a\",\"b\") ON CONFLICT REPLACE\n"
                       ");");

    QTest::newRow("autoincrement")
        << std::string("CREATE TABLE t(a INTEGER PRIMARY KEY ON CONFLICT REPLACE AUTOINCREMENT, b TEXT)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\t\"b\"\tTEXT,\n"
                       "\tPRIMARY KEY(\"a\" AUTOINCREMENT) ON CONFLICT REPLACE\n"
                       ");");

    QTest::newRow("autoincrement table constraint")
        << std::string("CREATE TABLE t(a INTEGER, b TEXT, PRIMARY KEY(a AUTOINCREMENT) ON CONFLICT FAIL)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\t\"b\"\tTEXT,\n"
                       "\tPRIMARY KEY(\"a\" AUTOINCREMENT) ON CONFLICT FAIL\n"
                       ");");

    QTest::newRow("combined with other column constraints")
        << std::string("CREATE TABLE t(a TEXT NOT NULL ON CONFLICT REPLACE DEFAULT 'x' UNIQUE ON CONFLICT IGNORE COLLATE NOCASE)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tTEXT NOT NULL ON CONFLICT REPLACE DEFAULT 'x' UNIQUE ON CONFLICT IGNORE COLLATE NOCASE\n"
                       ");");

    QTest::newRow("without rowid")
        << std::string("CREATE TABLE t(a TEXT PRIMARY KEY ON CONFLICT IGNORE, b TEXT) WITHOUT ROWID")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tTEXT,\n"
                       "\t\"b\"\tTEXT,\n"
                       "\tPRIMARY KEY(\"a\") ON CONFLICT IGNORE\n"
                       ") WITHOUT ROWID;");

    // SQLite also accepts a conflict clause on a table CHECK constraint (it is a no-op there) and on the NULL column constraint.
    // The parser must not reject these definitions because it would then no longer understand the table at all.
    QTest::newRow("table check constraint")
        << std::string("CREATE TABLE t(a INTEGER, CONSTRAINT ck CHECK(a > 0) ON CONFLICT IGNORE)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\tCONSTRAINT \"ck\" CHECK(\"a\" > 0) ON CONFLICT IGNORE\n"
                       ");");

    QTest::newRow("null column constraint")
        << std::string("CREATE TABLE t(a INTEGER NULL ON CONFLICT IGNORE, b TEXT NOT NULL ON CONFLICT FAIL)")
        << std::string("CREATE TABLE \"t\" (\n"
                       "\t\"a\"\tINTEGER,\n"
                       "\t\"b\"\tTEXT NOT NULL ON CONFLICT FAIL\n"
                       ");");

    // Every conflict action for every kind of constraint
    const char* const actions[] = {"ROLLBACK", "ABORT", "FAIL", "IGNORE", "REPLACE"};
    for(const char* action : actions)
    {
        const std::string a = action;
        const std::string head = "CREATE TABLE \"t\" (\n";

        QTest::newRow(("column primary key " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER PRIMARY KEY ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER,\n\tPRIMARY KEY(\"a\") ON CONFLICT " + a + "\n);");
        QTest::newRow(("column not null " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER NOT NULL ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER NOT NULL ON CONFLICT " + a + "\n);");
        QTest::newRow(("column unique " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER UNIQUE ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER UNIQUE ON CONFLICT " + a + "\n);");
        QTest::newRow(("table primary key " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER, PRIMARY KEY(a) ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER,\n\tPRIMARY KEY(\"a\") ON CONFLICT " + a + "\n);");
        QTest::newRow(("table unique " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER, UNIQUE(a) ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER,\n\tUNIQUE(\"a\") ON CONFLICT " + a + "\n);");
        QTest::newRow(("table check " + a).c_str())
            << std::string("CREATE TABLE t(a INTEGER, CHECK(a > 0) ON CONFLICT " + a + ")")
            << std::string(head + "\t\"a\"\tINTEGER,\n\tCHECK(\"a\" > 0) ON CONFLICT " + a + "\n);");
    }
}

void TestTable::onConflictSurvivesTableEdits()
{
    // The Edit Table dialog works on a copy of the parsed table, changes it using the functions of the model and then the table is
    // recreated from the SQL statement of the changed copy (see DBBrowserDB::alterTable()). Check that editing a table does not strip
    // any of its ON CONFLICT clauses.
    TablePtr parsed = Table::parseSQL("CREATE TABLE t(a INTEGER PRIMARY KEY ON CONFLICT REPLACE, b TEXT NOT NULL ON CONFLICT IGNORE, "
                                      "c TEXT UNIQUE ON CONFLICT FAIL, d TEXT, UNIQUE(c, d) ON CONFLICT ROLLBACK)");
    QVERIFY(parsed->fullyParsed());
    const std::string original_sql = parsed->sql();

    Table edited(*parsed);

    // Rename the table and a column which is part of a constraint
    edited.setName("t_new");
    findField(edited, "c")->setName("c2");
    edited.renameKeyInAllConstraints("c", "c2");

    // Modify other properties of the columns which carry a conflict clause
    findField(edited, "b")->setType("VARCHAR");
    findField(edited, "b")->setDefaultValue("'x'");
    findField(edited, "c2")->setCheck("c2 <> ''");

    // Extend and shrink the primary key again
    edited.addKeyToConstraint(edited.primaryKey(), "d");
    edited.removeKeyFromConstraint(edited.primaryKey(), "d");

    // Add a new column and remove the column d which is also used in the unique constraint
    edited.fields.emplace_back("e", "TEXT");
    removeField(edited, "d");
    edited.removeKeyFromAllConstraints("d");

    QCOMPARE(QString::fromStdString(edited.sql()),
             QString("CREATE TABLE \"t_new\" (\n"
                     "\t\"a\"\tINTEGER,\n"
                     "\t\"b\"\tVARCHAR NOT NULL ON CONFLICT IGNORE DEFAULT 'x',\n"
                     "\t\"c2\"\tTEXT CHECK(c2 <> '') UNIQUE ON CONFLICT FAIL,\n"
                     "\t\"e\"\tTEXT,\n"
                     "\tPRIMARY KEY(\"a\") ON CONFLICT REPLACE,\n"
                     "\tUNIQUE(\"c2\") ON CONFLICT ROLLBACK\n"
                     ");"));

    // The table which was edited must not have been touched
    QCOMPARE(QString::fromStdString(parsed->sql()), QString::fromStdString(original_sql));

    // Changing the conflict action of the primary key (what the combo box in the dialog does) must show up in the SQL
    edited.primaryKey()->setConflictAction("ABORT");
    QVERIFY(edited.sql().find("PRIMARY KEY(\"a\") ON CONFLICT ABORT") != std::string::npos);
}

void TestTable::parseTest()
{
    QFETCH(std::string, sql);

    Table tab(*Table::parseSQL(sql));
    QVERIFY(tab.fullyParsed());
}

void TestTable::parseTest_data()
{
    // These are some rather unspecific queries but we include them here to test some basic parser features. They are
    // extracted from this file: https://www.sqlite.org/cgi/src/artifact/1c602347e73ab80b

    QTest::addColumn<std::string>("sql");

    QTest::newRow("1") << std::string("CREATE TABLE t1(c1 one)");
    QTest::newRow("2") << std::string("CREATE TABLE t1(c1 one two)");
    QTest::newRow("3") << std::string("CREATE TABLE t1(c1 one two three)");
    QTest::newRow("4") << std::string("CREATE TABLE t1(c1 one two three four)");
    QTest::newRow("5") << std::string("CREATE TABLE t1(c1 one two three four(14))");
    QTest::newRow("6") << std::string("CREATE TABLE t1(c1 one two three four(14, 22))");
    QTest::newRow("7") << std::string("CREATE TABLE t1(c1 var(+14, -22.3))");
    QTest::newRow("8") << std::string("CREATE TABLE t1(c1 var(1.0e10))");
    QTest::newRow("9") << std::string("CREATE TABLE t1(c1 text PRIMARY KEY)");
    QTest::newRow("10") << std::string("CREATE TABLE t1(c1 text PRIMARY KEY ASC)");
    QTest::newRow("11") << std::string("CREATE TABLE t1(c1 text PRIMARY KEY DESC)");
    QTest::newRow("12") << std::string("CREATE TABLE t1(c1 text CONSTRAINT cons PRIMARY KEY DESC)");
    QTest::newRow("13") << std::string("CREATE TABLE t1(c1 text NOT NULL)");
    QTest::newRow("14") << std::string("CREATE TABLE t1(c1 text CONSTRAINT nm NOT NULL)");
    QTest::newRow("15") << std::string("CREATE TABLE t1(c1 text NULL)");
    QTest::newRow("16") << std::string("CREATE TABLE t1(c1 text CONSTRAINT nm NULL)");
    QTest::newRow("17") << std::string("CREATE TABLE t1(c1 text UNIQUE)");
    QTest::newRow("18") << std::string("CREATE TABLE t1(c1 text CONSTRAINT un UNIQUE)");
    QTest::newRow("19") << std::string("CREATE TABLE t1(c1 text CHECK(c1!=0))");
    QTest::newRow("20") << std::string("CREATE TABLE t1(c1 text CONSTRAINT chk CHECK(c1!=0))");
    QTest::newRow("21") << std::string("CREATE TABLE t1(c1 text DEFAULT 1)");
    QTest::newRow("22") << std::string("CREATE TABLE t1(c1 text DEFAULT -1)");
    QTest::newRow("23") << std::string("CREATE TABLE t1(c1 text DEFAULT +1)");
    QTest::newRow("24") << std::string("CREATE TABLE t1(c1 text DEFAULT -45.8e22)");
    QTest::newRow("25") << std::string("CREATE TABLE t1(c1 text DEFAULT (1+1))");
    QTest::newRow("26") << std::string("CREATE TABLE t1(c1 text CONSTRAINT \"1 2\" DEFAULT (1+1))");
    QTest::newRow("27") << std::string("CREATE TABLE t1(c1 text COLLATE nocase)");
    QTest::newRow("28") << std::string("CREATE TABLE t1(c1 text CONSTRAINT 'a x' COLLATE nocase)");
    QTest::newRow("29") << std::string("CREATE TABLE t1(c1 REFERENCES t2)");
    QTest::newRow("30") << std::string("CREATE TABLE t1(c1 CONSTRAINT abc REFERENCES t2)");
    QTest::newRow("31") << std::string("CREATE TABLE t1(c1 PRIMARY KEY NOT NULL UNIQUE CHECK(c1 IS 'ten') DEFAULT 123 REFERENCES t1);");
    QTest::newRow("32") << std::string("CREATE TABLE t1(c1 REFERENCES t1 DEFAULT 123 CHECK(c1 IS 'ten') UNIQUE NOT NULL PRIMARY KEY);");
    QTest::newRow("33") << std::string("CREATE TABLE t1(c1, c2, PRIMARY KEY(c1))");
    QTest::newRow("34") << std::string("CREATE TABLE t1(c1, c2, PRIMARY KEY(c1, c2))");
    QTest::newRow("35") << std::string("CREATE TABLE t1(c1, c2, PRIMARY KEY(c1, c2) ON CONFLICT IGNORE)");
    QTest::newRow("36") << std::string("CREATE TABLE t1(c1, c2, UNIQUE(c1))");
    QTest::newRow("37") << std::string("CREATE TABLE t1(c1, c2, UNIQUE(c1, c2))");
    QTest::newRow("38") << std::string("CREATE TABLE t1(c1, c2, UNIQUE(c1, c2) ON CONFLICT IGNORE)");
    QTest::newRow("39") << std::string("CREATE TABLE t1(c1, c2, CHECK(c1 IS NOT c2))");
    QTest::newRow("40") << std::string("CREATE TABLE t1(c1, c2, FOREIGN KEY(c1) REFERENCES t2)");
    QTest::newRow("41") << std::string("CREATE TABLE t1(col1, col2 TEXT, col3 INTEGER UNIQUE, col4 VARCHAR(10, 10) PRIMARY KEY, \"name with spaces\" REFERENCES t1);");
    QTest::newRow("42") << std::string("CREATE TABLE t1(a, b, c)");
    QTest::newRow("43") << std::string("CREATE TEMP TABLE t1(a, b, c)");
    QTest::newRow("44") << std::string("CREATE TEMPORARY TABLE t1(a, b, c)");
    QTest::newRow("45") << std::string("CREATE TABLE IF NOT EXISTS t1(a, b, c)");
    QTest::newRow("46") << std::string("CREATE TEMP TABLE IF NOT EXISTS t1(a, b, c)");
    QTest::newRow("47") << std::string("CREATE TEMPORARY TABLE IF NOT EXISTS t1(a, b, c)");
    QTest::newRow("48") << std::string("CREATE TABLE main.t1(a, b, c)");
    QTest::newRow("49") << std::string("CREATE TEMP TABLE temp.t1(a, b, c)");
    QTest::newRow("50") << std::string("CREATE TEMPORARY TABLE temp.t1(a, b, c)");
    QTest::newRow("51") << std::string("CREATE TABLE IF NOT EXISTS main.t1(a, b, c)");
    QTest::newRow("52") << std::string("CREATE TEMP TABLE IF NOT EXISTS temp.t1(a, b, c)");
    QTest::newRow("53") << std::string("CREATE TEMPORARY TABLE IF NOT EXISTS temp.t1(a, b, c)");
    QTest::newRow("54") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH FULL ON DELETE SET NULL ON UPDATE RESTRICT DEFERRABLE)");
    QTest::newRow("55") << std::string("CREATE TABLE t1(a REFERENCES t2(x) ON DELETE RESTRICT ON UPDATE SET NULL MATCH FULL NOT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("56") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH PARTIAL ON DELETE SET NULL ON UPDATE CASCADE DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("57") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH PARTIAL ON DELETE RESTRICT ON UPDATE SET DEFAULT )");
    QTest::newRow("58") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH PARTIAL ON DELETE RESTRICT ON UPDATE RESTRICT DEFERRABLE)");
    QTest::newRow("59") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH PARTIAL ON DELETE NO ACTION ON UPDATE SET DEFAULT NOT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("60") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE SET NULL ON UPDATE CASCADE NOT DEFERRABLE)");
    QTest::newRow("61") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE SET DEFAULT ON UPDATE SET NULL DEFERRABLE)");
    QTest::newRow("62") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE SET DEFAULT  NOT DEFERRABLE)");
    QTest::newRow("63") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE RESTRICT ON UPDATE SET DEFAULT NOT DEFERRABLE INITIALLY DEFERRED)");
    QTest::newRow("64") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE RESTRICT ON UPDATE CASCADE NOT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("65") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH SIMPLE ON DELETE NO ACTION ON UPDATE SET DEFAULT NOT DEFERRABLE)");
    QTest::newRow("66") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH STICK ON DELETE CASCADE ON UPDATE CASCADE DEFERRABLE)");
    QTest::newRow("67") << std::string("CREATE TABLE t1(a REFERENCES t2(x) MATCH STICK ON UPDATE SET NULL NOT DEFERRABLE INITIALLY DEFERRED)");
    QTest::newRow("68") << std::string("CREATE TABLE t1(a REFERENCES t2(x) ON DELETE SET NULL ON UPDATE NO ACTION DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("69") << std::string("CREATE TABLE t1(a REFERENCES t2(x) ON DELETE RESTRICT ON UPDATE NO ACTION NOT DEFERRABLE)");
    QTest::newRow("70") << std::string("CREATE TABLE t1(a REFERENCES t2(x) NOT DEFERRABLE INITIALLY DEFERRED)");
    QTest::newRow("71") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH FULL ON DELETE SET NULL ON UPDATE SET NULL DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("72") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH FULL ON DELETE SET NULL ON UPDATE SET DEFAULT NOT DEFERRABLE)");
    QTest::newRow("73") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH FULL ON DELETE SET DEFAULT ON UPDATE SET NULL )");
    QTest::newRow("74") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH FULL ON DELETE CASCADE NOT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("75") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH PARTIAL ON DELETE SET NULL ON UPDATE RESTRICT NOT DEFERRABLE)");
    QTest::newRow("76") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH PARTIAL ON DELETE SET NULL ON UPDATE NO ACTION DEFERRABLE)");
    QTest::newRow("77") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH PARTIAL ON DELETE CASCADE ON UPDATE SET DEFAULT )");
    QTest::newRow("78") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH PARTIAL NOT DEFERRABLE)");
    QTest::newRow("79") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH SIMPLE ON DELETE SET DEFAULT ON UPDATE CASCADE DEFERRABLE)");
    QTest::newRow("80") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH STICK ON DELETE SET NULL ON UPDATE NO ACTION DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("81") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH STICK ON DELETE NO ACTION ON UPDATE SET DEFAULT NOT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("82") << std::string("CREATE TABLE t1(a REFERENCES t2 MATCH STICK ON UPDATE SET DEFAULT DEFERRABLE INITIALLY IMMEDIATE)");
    QTest::newRow("83") << std::string("CREATE TABLE t1(a REFERENCES t2 ON DELETE RESTRICT ON UPDATE NO ACTION DEFERRABLE INITIALLY DEFERRED)");
    QTest::newRow("84") << std::string("CREATE TABLE sqlit_abc(a, b, c)");
    QTest::newRow("85") << std::string("CREATE TABLE temp.sqlitehelloworld(x)");
    QTest::newRow("86") << std::string("CREATE TABLE auxa.\"sqlite\"(x, y)");
    QTest::newRow("87") << std::string("CREATE TABLE auxb.\"sqlite-\"(z)");
    QTest::newRow("88") << std::string("CREATE TABLE \"SQLITE-TBL\"(z)");
    QTest::newRow("89") << std::string("CREATE TABLE main.abc(a, b, c)");
    QTest::newRow("90") << std::string("CREATE TABLE temp.helloworld(x)");
    QTest::newRow("91") << std::string("CREATE TABLE auxa.\"t 1\"(x, y)");
    QTest::newRow("92") << std::string("CREATE TABLE auxb.xyz(z)");
    QTest::newRow("93") << std::string("CREATE TABLE main.abc(a, b, c)");
    QTest::newRow("94") << std::string("CREATE TABLE main.t1(a, b, c)");
    QTest::newRow("95") << std::string("CREATE TABLE temp.tmp(a, b, c)");
    QTest::newRow("96") << std::string("CREATE TABLE auxb.tbl(x, y)");
    QTest::newRow("97") << std::string("CREATE TABLE auxb.t1(k, v)");
    QTest::newRow("98") << std::string("CREATE TABLE auxa.next(c, d)");
    QTest::newRow("99") << std::string("CREATE TEMP TABLE t1(a, b)");
    QTest::newRow("100") << std::string("CREATE TEMPORARY TABLE t2(a, b)");
    QTest::newRow("101") << std::string("CREATE TEMP TABLE temp.t1(a, b)");
    QTest::newRow("102") << std::string("CREATE TEMPORARY TABLE temp.t2(a, b)");
    QTest::newRow("103") << std::string("CREATE TEMP TABLE TEMP.t3(a, b)");
    QTest::newRow("104") << std::string("CREATE TEMPORARY TABLE TEMP.xxx(x)");
    QTest::newRow("105") << std::string("CREATE TABLE t1(a, b)");
    QTest::newRow("106") << std::string("CREATE TABLE t2(a, b)");
    QTest::newRow("107") << std::string("CREATE TABLE t3(a, b)");
    QTest::newRow("108") << std::string("CREATE TABLE xxx(x)");
    QTest::newRow("109") << std::string("CREATE TABLE auxa.t1(a, b)");
    QTest::newRow("110") << std::string("CREATE TABLE auxa.i1(a, b)");
    QTest::newRow("111") << std::string("CREATE TABLE auxa.v1(a, b)");
    QTest::newRow("112") << std::string("CREATE TABLE tbl1(a, b)");
    QTest::newRow("113") << std::string("CREATE TABLE idx1(a, b)");
    QTest::newRow("114") << std::string("CREATE TABLE view1(a, b)");
    QTest::newRow("115") << std::string("CREATE TABLE IF NOT EXISTS t1(a, b)");
    QTest::newRow("116") << std::string("CREATE TABLE IF NOT EXISTS auxa.tbl1(a, b)");
    QTest::newRow("117") << std::string("CREATE TABLE IF NOT EXISTS v1(a, b)");
    QTest::newRow("118") << std::string("CREATE TABLE IF NOT EXISTS auxa.view1(a, b)");
    QTest::newRow("119") << std::string("CREATE TABLE t1(a, b, c);");
    QTest::newRow("120") << std::string("CREATE TABLE t2(d, e, f);");
    QTest::newRow("121") << std::string("CREATE TABLE t3(g BIGINT, h VARCHAR(10));");
    QTest::newRow("122") << std::string("CREATE TABLE t4(i BLOB, j ANYOLDATA);");
    QTest::newRow("123") << std::string("CREATE TABLE t5(k FLOAT, l INTEGER);");
    QTest::newRow("124") << std::string("CREATE TABLE t6(m DEFAULT 10, n DEFAULT 5, PRIMARY KEY(m, n));");
    QTest::newRow("125") << std::string("CREATE TABLE t7(x INTEGER PRIMARY KEY);");
    QTest::newRow("126") << std::string("CREATE TABLE t8(o COLLATE nocase DEFAULT 'abc');");
    QTest::newRow("127") << std::string("CREATE TABLE t9(p NOT NULL, q DOUBLE CHECK (q!=0), r STRING UNIQUE);");
    QTest::newRow("128") << std::string("CREATE TABLE t1(x VARCHAR(10), y INTEGER, z DOUBLE);");
    QTest::newRow("129") << std::string("CREATE TABLE t2(a DATETIME, b STRING, c REAL);");
    QTest::newRow("130") << std::string("CREATE TABLE t3(o, t);");
    QTest::newRow("131") << std::string("CREATE TABLE t4(a DEFAULT NULL,b DEFAULT 'string constant',c DEFAULT X'424C4F42',d DEFAULT 1,e DEFAULT -1,f DEFAULT 3.14,g DEFAULT -3.14,h DEFAULT ( substr('abcd', 0, 2) || 'cd' ),i DEFAULT CURRENT_TIME,j DEFAULT CURRENT_DATE,k DEFAULT CURRENT_TIMESTAMP);");
    QTest::newRow("132") << std::string("CREATE TABLE t5(x DEFAULT ( 'abc' ))");
    QTest::newRow("133") << std::string("CREATE TABLE t5(x DEFAULT ( 1 IN (1, 2, 3) ))");
    QTest::newRow("134") << std::string("CREATE TABLE t5(a DEFAULT NULL,  b DEFAULT 'text value',  c DEFAULT X'424C4F42',d DEFAULT -45678.6,e DEFAULT 394507);");
    QTest::newRow("135") << std::string("CREATE TABLE t6(a DEFAULT ( nextint() ), b DEFAULT ( nextint() ));");
    QTest::newRow("136") << std::string("CREATE TABLE t7(a DEFAULT CURRENT_TIME, b DEFAULT CURRENT_DATE, c DEFAULT CURRENT_TIMESTAMP);");
    QTest::newRow("137") << std::string("CREATE TABLE t8(a COLLATE nocase, b COLLATE rtrim, c COLLATE binary, d);");
    QTest::newRow("138") << std::string("CREATE TABLE t1(a, b, c)");
    QTest::newRow("139") << std::string("CREATE TABLE t2(a PRIMARY KEY, b, c)");
    QTest::newRow("140") << std::string("CREATE TABLE t3(a, b, c, PRIMARY KEY(a))");
    QTest::newRow("141") << std::string("CREATE TABLE t4(a, b, c, PRIMARY KEY(c,b,a))");
    QTest::newRow("142") << std::string("CREATE TABLE t5(a, b INTEGER PRIMARY KEY, c)");
    QTest::newRow("143") << std::string("CREATE TABLE t5(a PRIMARY KEY, b, c)");
    QTest::newRow("144") << std::string("CREATE TABLE t5(a, b, c, PRIMARY KEY(a))");
    QTest::newRow("145") << std::string("CREATE TABLE t5(a, b, c, PRIMARY KEY(c,b,a))");
    QTest::newRow("146") << std::string("CREATE TABLE t5(a, b INTEGER PRIMARY KEY, c)");
    QTest::newRow("147") << std::string("CREATE TABLE t1(a UNIQUE, b UNIQUE)");
    QTest::newRow("148") << std::string("CREATE TABLE t2(a UNIQUE, b, c, UNIQUE(c, b))");
    QTest::newRow("149") << std::string("CREATE TABLE t3(a, b, c, UNIQUE(a), UNIQUE(b), UNIQUE(c))");
    QTest::newRow("150") << std::string("CREATE TABLE t4(a, b, c, UNIQUE(a, b, c))");
    QTest::newRow("151") << std::string("CREATE TABLE t1(a TEXT PRIMARY KEY, b)");
    QTest::newRow("152") << std::string("CREATE TABLE t1(a INTEGER PRIMARY KEY, b)");
    QTest::newRow("153") << std::string("CREATE TABLE t1(a TEXT UNIQUE, b)");
    QTest::newRow("154") << std::string("CREATE TABLE t1(a PRIMARY KEY, b TEXT UNIQUE)");
    QTest::newRow("155") << std::string("CREATE TABLE t1(a PRIMARY KEY, b, c, UNIQUE(c, b))");
    QTest::newRow("156") << std::string("CREATE TABLE t1(a, b PRIMARY KEY);");
    QTest::newRow("157") << std::string("CREATE TABLE t2(a, b, c, UNIQUE(b, c));");
    QTest::newRow("158") << std::string("CREATE TABLE x1(a TEXT, b INTEGER CHECK( b>0 ));");
    QTest::newRow("159") << std::string("CREATE TABLE t1(a TEXT, b INTEGER, CHECK( b>0 ));");
    QTest::newRow("160") << std::string("CREATE TABLE x2(a CHECK( a||b ), b);");
    QTest::newRow("161") << std::string("CREATE TABLE t2(a, b, CHECK( a||b ));");
    QTest::newRow("162") << std::string("CREATE TABLE t1(a NOT NULL, b)");
    QTest::newRow("163") << std::string("CREATE TABLE t2(a PRIMARY KEY NOT NULL, b)");
    QTest::newRow("164") << std::string("CREATE TABLE t3(a NOT NULL, b NOT NULL, c NOT NULL UNIQUE)");
    QTest::newRow("165") << std::string("CREATE TABLE t1_ab(a PRIMARY KEY ON CONFLICT ABORT, b);");
    QTest::newRow("166") << std::string("CREATE TABLE t1_ro(a PRIMARY KEY ON CONFLICT ROLLBACK, b);");
    QTest::newRow("167") << std::string("CREATE TABLE t1_ig(a PRIMARY KEY ON CONFLICT IGNORE, b);");
    QTest::newRow("168") << std::string("CREATE TABLE t1_fa(a PRIMARY KEY ON CONFLICT FAIL, b);");
    QTest::newRow("169") << std::string("CREATE TABLE t1_re(a PRIMARY KEY ON CONFLICT REPLACE, b);");
    QTest::newRow("170") << std::string("CREATE TABLE t1_xx(a PRIMARY KEY, b);");
    QTest::newRow("171") << std::string("CREATE TABLE t2_ab(a, b NOT NULL ON CONFLICT ABORT);");
    QTest::newRow("172") << std::string("CREATE TABLE t2_ro(a, b NOT NULL ON CONFLICT ROLLBACK);");
    QTest::newRow("173") << std::string("CREATE TABLE t2_ig(a, b NOT NULL ON CONFLICT IGNORE);");
    QTest::newRow("174") << std::string("CREATE TABLE t2_fa(a, b NOT NULL ON CONFLICT FAIL);");
    QTest::newRow("175") << std::string("CREATE TABLE t2_re(a, b NOT NULL ON CONFLICT REPLACE);");
    QTest::newRow("176") << std::string("CREATE TABLE t2_xx(a, b NOT NULL);");
    QTest::newRow("177") << std::string("CREATE TABLE t3_ab(a, b, UNIQUE(a, b) ON CONFLICT ABORT);");
    QTest::newRow("178") << std::string("CREATE TABLE t3_ro(a, b, UNIQUE(a, b) ON CONFLICT ROLLBACK);");
    QTest::newRow("179") << std::string("CREATE TABLE t3_ig(a, b, UNIQUE(a, b) ON CONFLICT IGNORE);");
    QTest::newRow("180") << std::string("CREATE TABLE t3_fa(a, b, UNIQUE(a, b) ON CONFLICT FAIL);");
    QTest::newRow("181") << std::string("CREATE TABLE t3_re(a, b, UNIQUE(a, b) ON CONFLICT REPLACE);");
    QTest::newRow("182") << std::string("CREATE TABLE t3_xx(a, b, UNIQUE(a, b));");
    QTest::newRow("183") << std::string("CREATE TABLE t4(a, b CHECK (b!=10));");
    QTest::newRow("184") << std::string("CREATE TABLE t2(oid, b);");
    QTest::newRow("185") << std::string("CREATE TABLE t3(a, _rowid_);");
    QTest::newRow("186") << std::string("CREATE TABLE t4(a, b, rowid);");
    QTest::newRow("187") << std::string("CREATE TABLE t5(pk integer primary key)");
    QTest::newRow("188") << std::string("CREATE TABLE t5(pk integer, primary key(pk))");
    QTest::newRow("189") << std::string("CREATE TABLE t5(pk integer, v integer, primary key(pk))");
    QTest::newRow("190") << std::string("CREATE TABLE t5(pk integer, v integer, primary key(pk, v))");
    QTest::newRow("191") << std::string("CREATE TABLE t5(pk int, v integer, primary key(pk, v))");
    QTest::newRow("192") << std::string("CREATE TABLE t5(pk int, v integer, primary key(pk))");
    QTest::newRow("193") << std::string("CREATE TABLE t5(pk int primary key, v integer)");
    QTest::newRow("194") << std::string("CREATE TABLE t5(pk inTEger primary key)");
    QTest::newRow("195") << std::string("CREATE TABLE t5(pk inteGEr, primary key(pk))");
    QTest::newRow("196") << std::string("CREATE TABLE t5(pk INTEGER, v integer, primary key(pk))");
    QTest::newRow("197") << std::string("CREATE TABLE t6(pk INT primary key);");
    QTest::newRow("198") << std::string("CREATE TABLE t7(pk BIGINT primary key);");
    QTest::newRow("199") << std::string("CREATE TABLE t8(pk SHORT INTEGER primary key);");
    QTest::newRow("200") << std::string("CREATE TABLE t9(pk UNSIGNED INTEGER primary key);");
    QTest::newRow("201") << std::string("CREATE TABLE t(x INTEGER PRIMARY KEY ASC, y, z)");
    QTest::newRow("202") << std::string("CREATE TABLE t(x INTEGER, y, z, PRIMARY KEY(x ASC))");
    QTest::newRow("203") << std::string("CREATE TABLE t(x INTEGER, y, z, PRIMARY KEY(x DESC))");
    QTest::newRow("204") << std::string("CREATE TABLE t(x INTEGER PRIMARY KEY DESC, y, z)");
}
