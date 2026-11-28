#ifndef TESTSQLEXECUTIONCONTROLLER_H
#define TESTSQLEXECUTIONCONTROLLER_H

#include <QObject>

class TestSqlExecutionController : public QObject
{
    Q_OBJECT

private slots:
    void rowsAreLoadedIntoModel();
    void errorStopsExecution();
    void statementsWithoutRowsAreLogged();
};

#endif // TESTSQLEXECUTIONCONTROLLER_H
