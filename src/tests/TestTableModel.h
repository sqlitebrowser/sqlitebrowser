#ifndef TESTTABLEMODEL_H
#define TESTTABLEMODEL_H

#include <QObject>

class TestTableModel : public QObject
{
    Q_OBJECT

private slots:
    void setDataOnCachedRow();
    void setDataOnUncachedRowLoadsRowAndUpdates();
    void dumpViewWithTrailingComment();
    void dumpAutoincrementCounters();
    void returningClause_data();
    void returningClause();
};

#endif // TESTTABLEMODEL_H
