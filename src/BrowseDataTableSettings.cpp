#include "TableBrowser.h"

#include <algorithm>
#include <type_traits>
#include <utility>

void BrowseDataTableSettings::updateColumnNames(const std::vector<std::string>& names)
{
    if(columnNames == names)
        return;

    // Older project files only have positions. Adopt the schema on first use.
    if(!columnNames.empty())
    {
        std::map<std::string, size_t> positions;
        for(size_t i = 0; i < names.size(); ++i)
            positions.emplace(names[i], i + 1);

        // The model reserves section zero for the row identifier, even when hidden.
        std::map<size_t, size_t> sections{{0, 0}};
        for(size_t i = 0; i < columnNames.size(); ++i)
        {
            const auto it = positions.find(columnNames[i]);
            if(it != positions.end())
                sections.emplace(i + 1, it->second);
            else
            {
                filterValues.erase(columnNames[i]);
                sortColumns.erase(std::remove_if(sortColumns.begin(), sortColumns.end(), [&](const sqlb::OrderBy& sort) {
                    return !sort.is_expression && sort.expr == columnNames[i];
                }), sortColumns.end());
            }
        }

        const auto remap = [&](auto& settings) {
            typename std::decay<decltype(settings)>::type updated;
            for(auto& setting : settings)
            {
                const auto section = sections.find(setting.first);
                if(section != sections.end())
                    updated.emplace(section->second, std::move(setting.second));
            }
            settings.swap(updated);
        };
        remap(columnWidths);
        remap(hiddenColumns);
        remap(displayFormats);
        remap(condFormats);
        remap(rowIdFormats);
    }
    columnNames = names;
}
