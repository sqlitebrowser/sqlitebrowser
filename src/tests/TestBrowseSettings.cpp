#include "TableBrowser.h"

#include <QtTest>

class TestBrowseSettings : public QObject
{
    Q_OBJECT

private slots:
    void keepSettingsWithTheirColumns()
    {
        BrowseDataTableSettings settings;
        settings.displayFormats[2] = "printf('%04d', value)";
        settings.columnWidths = {{0, 60}, {2, 177}};
        settings.hiddenColumns[3] = true;
        settings.condFormats[2] = {};
        settings.rowIdFormats[0] = {};
        settings.sortColumns.emplace_back("value", sqlb::OrderBy::Descending);
        settings.filterValues["value"] = "> 100";

        // A legacy project has positions only. The model reserves section zero for its row id.
        settings.updateColumnNames({"id", "value", "note"});
        QCOMPARE(settings.displayFormats.at(2), QString("printf('%04d', value)"));

        settings.updateColumnNames({"note", "rowid", "id", "value"});
        QCOMPARE(settings.displayFormats.at(4), QString("printf('%04d', value)"));
        QCOMPARE(settings.columnWidths.at(4), 177);
        QCOMPARE(settings.columnWidths.at(0), 60);
        QVERIFY(settings.hiddenColumns.at(1));
        QVERIFY(settings.condFormats.count(4));
        QVERIFY(settings.rowIdFormats.count(0));
        QCOMPARE(settings.filterValues.at("value"), QString("> 100"));
        QCOMPARE(settings.sortColumns.size(), size_t(1));
        QVERIFY(settings.sortColumns.front() == sqlb::OrderBy("value", sqlb::OrderBy::Descending));

        // A newly added column at the same position must not inherit the dropped column's settings.
        settings.updateColumnNames({"note", "rowid", "id", "replacement"});
        QVERIFY(settings.displayFormats.empty());
        QVERIFY(settings.condFormats.empty());
        QVERIFY(settings.sortColumns.empty());
        QVERIFY(settings.filterValues.empty());
        QCOMPARE(settings.columnWidths.size(), size_t(1));
        QCOMPARE(settings.columnWidths.at(0), 60);
        QVERIFY(settings.hiddenColumns.at(1));
    }
};

QTEST_APPLESS_MAIN(TestBrowseSettings)
#include "TestBrowseSettings.moc"
