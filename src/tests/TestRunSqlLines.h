#ifndef TESTRUNSQLLINES_H
#define TESTRUNSQLLINES_H

#include <QObject>

class TestRunSqlLines : public QObject
{
    Q_OBJECT

private slots:
    // Executing a part of the SQL code (e.g. the current line) with multibyte characters in front of it
    void executeRangeAfterMultibyteText_data();
    void executeRangeAfterMultibyteText();
    void executeEverythingWithMultibyteText();
    void executeBlankRangeAfterMultibyteText();

    // Executing the current line must not run any statement that starts after the end of the line
    void executeCurrentLine_data();
    void executeCurrentLine();

    // A statement returning data has to be reported as such, also when it returns no rows
    void statementReturningNoRows_data();
    void statementReturningNoRows();

    void getCurrentLineRange_data();
    void getCurrentLineRange();
    void findStatementStart_data();
    void findStatementStart();
};

#endif // TESTRUNSQLLINES_H
