#include "TestProjectFile.h"
#include "../ProjectFile.h"

#include <QBuffer>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QtTest/QtTest>

QTEST_MAIN(TestProjectFile)

void TestProjectFile::browseDataTableSettingsXmlRoundTrip()
{
    auto table = std::make_shared<sqlb::Table>("items");
    table->fields.emplace_back("id", "INTEGER");
    table->fields.emplace_back("name", "TEXT");
    table->fields.emplace_back("price", "REAL");

    BrowseDataTableSettings original;
    original.columnNames = table->fieldNames();
    original.showRowid = true;
    original.encoding = "UTF-8";
    original.frozenColumns = 1;
    original.columnWidths[1] = 180;
    original.filterValues["name"] = "=widget";
    original.displayFormats[2] = "upper(\"name\")";
    original.hiddenColumns[3] = true;
    original.sortColumns.emplace_back("name", sqlb::OrderBy::Descending);
    original.globalFilters.emplace_back("foo");

    QByteArray xmlBytes;
    {
        QBuffer buf(&xmlBytes);
        QVERIFY(buf.open(QIODevice::WriteOnly));
        QXmlStreamWriter writer(&buf);
        writer.writeStartDocument();
        writer.writeStartElement("table");
        ProjectFile::saveBrowseDataTableSettings(original, table, writer);
        writer.writeEndElement();
        writer.writeEndDocument();
    }

    BrowseDataTableSettings restored;
    {
        QBuffer buf(&xmlBytes);
        QVERIFY(buf.open(QIODevice::ReadOnly));
        QXmlStreamReader reader(&buf);
        QVERIFY(reader.readNextStartElement());
        QCOMPARE(reader.name().toString(), QString("table"));
        ProjectFile::loadBrowseDataTableSettings(restored, table, reader);
        QVERIFY(!reader.hasError());
    }

    QCOMPARE(restored.showRowid, original.showRowid);
    QCOMPARE(restored.encoding, original.encoding);
    QCOMPARE(restored.frozenColumns, original.frozenColumns);
    QCOMPARE(restored.columnWidths[1], 180);
    QCOMPARE(restored.filterValues["name"], QString("=widget"));
    QCOMPARE(restored.displayFormats[2], QString("upper(\"name\")"));
    QCOMPARE(restored.hiddenColumns[3], true);
    QCOMPARE(restored.sortColumns.size(), size_t(1));
    QCOMPARE(QString::fromStdString(restored.sortColumns[0].expr), QString("name"));
    QCOMPARE(restored.sortColumns[0].direction, sqlb::OrderBy::Descending);
    QCOMPARE(restored.globalFilters.size(), size_t(1));
    QCOMPARE(restored.globalFilters[0], QString("foo"));
}
