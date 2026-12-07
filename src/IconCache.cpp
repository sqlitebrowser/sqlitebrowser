#include "IconCache.h"

#include <QPainter>
#include <QPixmap>

QIcon IconCache::null_icon;
std::unordered_map<std::string, QIcon> IconCache::icons;
bool IconCache::flat_enabled = false;

QIcon IconCache::flatten(const QIcon& source, const QColor& tint)
{
    if (source.isNull())
        return source;

    // Keep the inked shape of the source (its alpha) and paint it in the tint
    // colour, yielding a flat monochrome glyph at every common icon size.
    QIcon result;
    const int sizes[] = {16, 20, 24, 32, 48, 64};
    for (int size : sizes) {
        const QPixmap sourcePixmap = source.pixmap(size, size);
        if (sourcePixmap.isNull())
            continue;

        QPixmap flat(sourcePixmap.size());
        flat.setDevicePixelRatio(sourcePixmap.devicePixelRatio());
        flat.fill(Qt::transparent);

        QPainter painter(&flat);
        painter.drawPixmap(0, 0, sourcePixmap);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(flat.rect(), tint);
        painter.end();

        result.addPixmap(flat);
    }

    return result.isNull() ? source : result;
}

void IconCache::setFlatStyle(bool enabled)
{
    flat_enabled = enabled;
}

const QIcon& IconCache::get(const std::string& name)
{
    // For the modern themes we deliberately hand out no icons so tree views,
    // docks and export dialogs render text-only (flat monochrome glyphs are only
    // used for the toolbar/menu actions, which don't go through this cache).
    if(flat_enabled)
        return null_icon;

    // Check if we already have an icon object with that name in the cache. If so, just return that
    auto it = icons.find(name);
    if(it != icons.end())
        return it->second;

    // If not, try to load an icon with that name and insert it into the cache
    QIcon icon(":/icons/" + QString::fromStdString(name));
    auto ins = icons.insert({name, icon});

    // If the insertion was successful, return the inserted icon object. If it was not, return a null icon.
    if(ins.second)
        return ins.first->second;
    else
        return null_icon;
}
