#ifndef TESTSQLOBJECTS_H
#define TESTSQLOBJECTS_H

#include <QObject>

class TestTable: public QObject
{
    Q_OBJECT
private slots:
    void sqlOutput();
    void sqlGraveAccentOutput();
    void sqlSquareBracketsOutput();
    void autoincrement();
    void notnull();
    void withoutRowid();
    void strict();
    void strictAndWithoutRowid();
    void foreignKeys();
    void uniqueConstraint();
    void addAndRemoveKeyInConstraint();
    void moveAutoIncrementPrimaryKey();
    void renameKeyInForeignKeys();
    void renameKeyInIndexConstraints();

    void parseSQL();
    void parseSQLSquareBrackets();
    void parseSQLdefaultexpr();
    void parseSQLMultiPk();
    void parseSQLForeignKey();
    void parseSQLSingleQuotes();
    void parseSQLKeywordInIdentifier();
    void parseSQLSomeKeywordsInIdentifier();
    void parseSQLWithoutRowid();
    void parseSQLStrictTable();
    void parseSQLStrictAndWithoutRowidTable();
    void parseNonASCIIChars();
    void parseNonASCIICharsEs();
    void parseSQLEscapedQuotes();
    void parseSQLForeignKeys();
    void parseSQLCheckConstraint();
    void renameColumnInCheckConstraints();
    void parseDefaultValues();
    void parseDoubleQuotedDefaultValues();
    void generatedColumnSql();
    void parseGeneratedColumns();
    void generatedColumnComparison();
    void createTableWithIn();
    void createTableWithNotLikeConstraint();
    void rowValues();
    void complexExpressions();
    void datetimeExpression();
    void extraParentheses();
    void moduloOperator();
    void complexExpression();
    void parseIdentifierWithDollar();

    void onConflictAccessors();
    void onConflictRoundTrip();
    void onConflictRoundTrip_data();
    void onConflictSurvivesTableEdits();

    void parseTest();
    void parseTest_data();
};

#endif
