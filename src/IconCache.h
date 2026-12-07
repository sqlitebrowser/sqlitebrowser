#ifndef ICONCACHE_H
#define ICONCACHE_H

#include <QIcon>
#include <QColor>

#include <string>
#include <unordered_map>

class IconCache
{
public:
    IconCache() = delete;

    static const QIcon& get(const std::string& name);

    // Recolour an arbitrary icon into a flat, single-colour glyph tinted with `tint`.
    static QIcon flatten(const QIcon& source, const QColor& tint);

    // When enabled (modern themes) the shared cache stops handing out icons, so
    // tree views / docks / export dialogs render text-only. 'get' returns a null
    // icon in that case.
    static void setFlatStyle(bool enabled);

private:
    static QIcon null_icon;
    static std::unordered_map<std::string, QIcon> icons;
    static bool flat_enabled;
};

#endif
