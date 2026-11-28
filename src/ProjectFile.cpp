#include "ProjectFile.h"
#include "CondFormat.h"
#include "GlobalFilter.h"
#include "PlotDock.h"

#include <QColor>
#include <QFont>
#include <QJsonArray>
#include <QJsonDocument>
#include <QTreeView>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>

namespace ProjectFile
{

void loadCondFormatMap(BrowseDataTableSettings::CondFormatMap& condFormats, QXmlStreamReader& xml, const QString& encoding)
{
    const QString endTag = xml.name().toString();
    while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != endTag) {
        if (xml.name() == QT_UNICODE_LITERAL("column")) {
            size_t index = xml.attributes().value("index").toUInt();
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("column")) {
                if (xml.name() == QT_UNICODE_LITERAL("format")) {
                    QString filter = xml.attributes().value("condition").toString();
                    QColor foreground(xml.attributes().value("foreground").toString());
                    QColor background(xml.attributes().value("background").toString());
                    QFont font;
                    font.fromString(xml.attributes().value("font").toString());
                    CondFormat::Alignment align = static_cast<CondFormat::Alignment>(xml.attributes().value("align").toInt());
                    condFormats[index].emplace_back(filter, foreground, background, font, align, encoding);
                    xml.skipCurrentElement();
                }
            }
        }
    }
}

void saveCondFormatMap(const QString& elementName, const BrowseDataTableSettings::CondFormatMap& condFormats, QXmlStreamWriter& xml)
{
    xml.writeStartElement(elementName);
    for(auto iter = condFormats.cbegin(); iter != condFormats.cend(); ++iter) {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(iter->first));
        for(const auto& format : iter->second) {
            xml.writeStartElement("format");
            xml.writeAttribute("condition", format.filter());
            xml.writeAttribute("background", format.backgroundColor().name());
            xml.writeAttribute("foreground", format.foregroundColor().name());
            xml.writeAttribute("font", format.font().toString());
            xml.writeAttribute("align", QString().setNum(format.alignment()));
            xml.writeEndElement();
        }
        xml.writeEndElement();
    }
    xml.writeEndElement();
}

void loadBrowseDataTableSettings(BrowseDataTableSettings& settings, sqlb::TablePtr obj, QXmlStreamReader& xml)
{
    const auto savedNames = QJsonDocument::fromJson(xml.attributes().value("column_names").toUtf8()).array();
    for(const auto& name : savedNames)
        settings.columnNames.push_back(name.toString().toStdString());
    if(settings.columnNames.empty())
        settings.columnNames = obj->fieldNames();

    settings.showRowid = xml.attributes().value("show_row_id").toInt();
    settings.encoding = xml.attributes().value("encoding").toString();
    settings.plotXAxis = xml.attributes().value("plot_x_axis").toString();
    settings.unlockViewPk = xml.attributes().value("unlock_view_pk").toString();
    if(xml.attributes().hasAttribute("freeze_columns"))
        settings.frozenColumns = xml.attributes().value("freeze_columns").toUInt();

    while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("table")) {
        if(xml.name() == QT_UNICODE_LITERAL("sort"))
        {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("sort"))
            {
                if(xml.name() == QT_UNICODE_LITERAL("column"))
                {
                    int index = xml.attributes().value("index").toInt();
                    int mode = xml.attributes().value("mode").toInt();
                    if(static_cast<size_t>(index) < settings.columnNames.size())
                        settings.sortColumns.emplace_back(settings.columnNames.at(static_cast<size_t>(index)), mode == Qt::AscendingOrder ? sqlb::OrderBy::Ascending : sqlb::OrderBy::Descending);
                    xml.skipCurrentElement();
                }
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("column_widths")) {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("column_widths")) {
                if (xml.name() == QT_UNICODE_LITERAL("column")) {
                    int index = xml.attributes().value("index").toInt();
                    settings.columnWidths[index] = xml.attributes().value("value").toInt();
                    xml.skipCurrentElement();
                }
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("filter_values")) {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("filter_values")) {
                if (xml.name() == QT_UNICODE_LITERAL("column")) {
                    size_t index = xml.attributes().value("index").toUInt();
                    QString value = xml.attributes().value("value").toString();
                    if(!value.isEmpty() && index < settings.columnNames.size())
                        settings.filterValues[settings.columnNames.at(index)] = value;
                    xml.skipCurrentElement();
                }
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("conditional_formats")) {
            loadCondFormatMap(settings.condFormats, xml, settings.encoding);
        } else if(xml.name() == QT_UNICODE_LITERAL("row_id_formats")) {
            loadCondFormatMap(settings.rowIdFormats, xml, settings.encoding);
        } else if(xml.name() == QT_UNICODE_LITERAL("display_formats")) {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("display_formats")) {
                if (xml.name() == QT_UNICODE_LITERAL("column")) {
                    size_t index = xml.attributes().value("index").toUInt();
                    settings.displayFormats[index] = xml.attributes().value("value").toString();
                    xml.skipCurrentElement();
                }
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("hidden_columns")) {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("hidden_columns")) {
                if (xml.name() == QT_UNICODE_LITERAL("column")) {
                    int index = xml.attributes().value("index").toInt();
                    settings.hiddenColumns[index] = xml.attributes().value("value").toInt();
                    xml.skipCurrentElement();
                }
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("plot_y_axes")) {
            while(xml.readNext() != QXmlStreamReader::EndElement && !xml.atEnd() && xml.name() != QT_UNICODE_LITERAL("plot_y_axes")) {
                QString y1AxisName;
                QString y2AxisName;
                PlotDock::PlotSettings y1AxisSettings;
                PlotDock::PlotSettings y2AxisSettings;
                if (xml.name() == QT_UNICODE_LITERAL("y_axis")) {
                    y1AxisName = xml.attributes().value("name").toString();
                    y1AxisSettings.lineStyle = xml.attributes().value("line_style").toInt();
                    y1AxisSettings.pointShape = xml.attributes().value("point_shape").toInt();
                    y1AxisSettings.colour = QColor(xml.attributes().value("colour").toString());
                    y1AxisSettings.active = xml.attributes().value("active").toInt();
                    xml.skipCurrentElement();
                }
                settings.plotYAxes[0][y1AxisName] = y1AxisSettings;
                if (xml.name() == QT_UNICODE_LITERAL("y2_axis")) {
                    y2AxisName = xml.attributes().value("name").toString();
                    y2AxisSettings.lineStyle = xml.attributes().value("line_style").toInt();
                    y2AxisSettings.pointShape = xml.attributes().value("point_shape").toInt();
                    y2AxisSettings.colour = QColor(xml.attributes().value("colour").toString());
                    y2AxisSettings.active = xml.attributes().value("active").toInt();
                    xml.skipCurrentElement();
                }
                settings.plotYAxes[1][y2AxisName] = y2AxisSettings;
            }
        } else if(xml.name() == QT_UNICODE_LITERAL("global_filter")) {
            GlobalFilter::load(settings.globalFilters, xml);
        }
    }
}

void saveBrowseDataTableSettings(const BrowseDataTableSettings& object, sqlb::TablePtr obj, QXmlStreamWriter& xml)
{
    // Keep numeric indices readable by older versions, and record the layout they refer to.
    QJsonArray names;
    for(const auto& name : object.columnNames)
        names.append(QString::fromStdString(name));
    xml.writeAttribute("column_names", QString::fromUtf8(QJsonDocument(names).toJson(QJsonDocument::Compact)));
    xml.writeAttribute("show_row_id", QString::number(object.showRowid));
    xml.writeAttribute("encoding", object.encoding);
    xml.writeAttribute("plot_x_axis", object.plotXAxis);
    xml.writeAttribute("unlock_view_pk", object.unlockViewPk);
    xml.writeAttribute("freeze_columns", QString::number(object.frozenColumns));

    xml.writeStartElement("sort");
    for(const auto& column : object.sortColumns)
    {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(sqlb::getFieldNumber(obj, column.expr)));
        xml.writeAttribute("mode", QString::number(column.direction));
        xml.writeEndElement();
    }
    xml.writeEndElement();

    xml.writeStartElement("column_widths");
    for(auto iter = object.columnWidths.cbegin(); iter != object.columnWidths.cend(); ++iter) {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(iter->first));
        xml.writeAttribute("value", QString::number(iter->second));
        xml.writeEndElement();
    }
    xml.writeEndElement();
    xml.writeStartElement("filter_values");
    for(auto iter = object.filterValues.cbegin(); iter != object.filterValues.cend(); ++iter) {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(sqlb::getFieldNumber(obj, iter->first)));
        xml.writeAttribute("value", iter->second);
        xml.writeEndElement();
    }
    xml.writeEndElement();
    saveCondFormatMap("conditional_formats", object.condFormats, xml);
    saveCondFormatMap("row_id_formats", object.rowIdFormats, xml);
    xml.writeStartElement("display_formats");
    for(auto iter = object.displayFormats.cbegin(); iter != object.displayFormats.cend(); ++iter) {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(iter->first));
        xml.writeAttribute("value", iter->second);
        xml.writeEndElement();
    }
    xml.writeEndElement();
    xml.writeStartElement("hidden_columns");
    for(auto iter = object.hiddenColumns.cbegin(); iter != object.hiddenColumns.cend(); ++iter) {
        xml.writeStartElement("column");
        xml.writeAttribute("index", QString::number(iter->first));
        xml.writeAttribute("value", QString::number(iter->second));
        xml.writeEndElement();
    }
    xml.writeEndElement();
    xml.writeStartElement("plot_y_axes");
    for(auto iter = object.plotYAxes[0].cbegin(); iter != object.plotYAxes[0].cend(); ++iter) {
        PlotDock::PlotSettings plotSettings = iter->second;
        xml.writeStartElement("y_axis");
        xml.writeAttribute("name", iter->first);
        xml.writeAttribute("line_style", QString::number(plotSettings.lineStyle));
        xml.writeAttribute("point_shape", QString::number(plotSettings.pointShape));
        xml.writeAttribute("colour", plotSettings.colour.name());
        xml.writeAttribute("active", QString::number(plotSettings.active));
        xml.writeEndElement();
    }
    for(auto iter = object.plotYAxes[1].cbegin(); iter != object.plotYAxes[1].cend(); ++iter) {
        PlotDock::PlotSettings plotSettings = iter->second;
        xml.writeStartElement("y2_axis");
        xml.writeAttribute("name", iter->first);
        xml.writeAttribute("line_style", QString::number(plotSettings.lineStyle));
        xml.writeAttribute("point_shape", QString::number(plotSettings.pointShape));
        xml.writeAttribute("colour", plotSettings.colour.name());
        xml.writeAttribute("active", QString::number(plotSettings.active));
        xml.writeEndElement();
    }
    xml.writeEndElement();
    GlobalFilter::save(object.globalFilters, xml);
}

void saveDbTreeState(const QTreeView* tree, QXmlStreamWriter& xml, QModelIndex index, int parent_row)
{
    for(int i = 0; i < tree->model()->rowCount(index); i++)
    {
        if(tree->isExpanded(tree->model()->index(i, 0, index)))
        {
            xml.writeStartElement("expanded_item");
            xml.writeAttribute("id", QString::number(i));
            xml.writeAttribute("parent", QString::number(parent_row));
            xml.writeEndElement();
        }

        saveDbTreeState(tree, xml, tree->model()->index(i, 0, index), i);
    }
}

} // namespace ProjectFile
