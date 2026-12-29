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
    void renameKeyInForeignKeys();

    void parseSQL();
    void parseSQLSquareBrackets();
    void parseSQLdefaultexpr();
    void parseSQLMultiPk();
    void parseSQLSortOrderInConstraints();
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
    void parseSQLMultiLineQuotedStrings();
    void parseSQLMultiLineQuotedStringsCRLF();
    void parseSQLForeignKeys();
    void parseSQLForeignKeyNotNull();
    void parseSQLCheckConstraint();
    void parseSQLMultipleCheckConstraints();
    void renameColumnInCheckConstraints();
    void parseDefaultValues();
    void parseDoubleQuotedDefaultValues();
    void createTableWithIn();
    void createTableWithNotLikeConstraint();
    void createTableWithNotLikeEscapeConstraint();
    void rowValues();
    void complexExpressions();
    void datetimeExpression();
    void extraParentheses();
    void moduloOperator();
    void doubleNegation();
    void jsonOperators();
    void keywordsAsFunctionNames();
    void generatedColumnTypes();
    void complexExpression();
    void caseExpressions();
    void parseIdentifierWithDollar();

    void onConflictAccessors();
    void onConflictRoundTrip();
    void onConflictRoundTrip_data();
    void onConflictSurvivesTableEdits();

    void parseTest();
    void parseTest_data();
};

#endif
