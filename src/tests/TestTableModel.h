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
    void returningClause_data();
    void returningClause();
    void alterTableUsedByOtherObjects_data();
    void alterTableUsedByOtherObjects();
    void alterTableRemoveColumn_data();
    void alterTableRemoveColumn();
    void alterTableMoveToOtherSchema();
};

#endif // TESTTABLEMODEL_H
