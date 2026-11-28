#ifndef PROJECTFILE_H
#define PROJECTFILE_H

#include "TableBrowser.h"
#include "sql/sqlitetypes.h"

#include <QModelIndex>
#include <QString>

class QTreeView;
class QXmlStreamReader;
class QXmlStreamWriter;

namespace ProjectFile
{
    void loadCondFormatMap(BrowseDataTableSettings::CondFormatMap& condFormats, QXmlStreamReader& xml, const QString& encoding);
    void saveCondFormatMap(const QString& elementName, const BrowseDataTableSettings::CondFormatMap& condFormats, QXmlStreamWriter& xml);

    void loadBrowseDataTableSettings(BrowseDataTableSettings& settings, sqlb::TablePtr obj, QXmlStreamReader& xml);
    void saveBrowseDataTableSettings(const BrowseDataTableSettings& object, sqlb::TablePtr obj, QXmlStreamWriter& xml);

    void saveDbTreeState(const QTreeView* tree, QXmlStreamWriter& xml, QModelIndex index = QModelIndex(), int parent_row = -1);
}

#endif // PROJECTFILE_H
