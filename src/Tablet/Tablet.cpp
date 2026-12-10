#include "../../include/ZNULL/Tablet/Tablet.hpp"
#include <string>

using namespace ZNull;

int Tablet::readToml() {
    try {
        toml_table_doc = toml::parse_file(filepath.string());
    } catch (const toml::parse_error &err) { return 1; }

    if (!toml_table_doc[table_name].is_table())
        toml_table_doc.insert_or_assign(table_name, toml::table{}); // Adds a table

    toml::table &table = *toml_table_doc[table_name].as_table();

    values_list.clear();

    for (const Option &option : option_list) {
        toml::node *table_value = table.get(option.name);

        if (table_value) {
            if (std::optional<std::string> value = table_value->value<std::string>()) {
                values_list[option.name] = *value;
                continue;
            }
        }

        values_list[option.name] = option.fallback;
        table.insert_or_assign(option.name, option.fallback);
    }

    return 0;
}

int Tablet::writeToml() {
    if (!toml_table_doc[table_name].is_table()) {
        toml_table_doc.insert_or_assign(table_name, toml::table{});
    }

    toml::table &table = *toml_table_doc[table_name].as_table();

    for (const auto &[key, value] : values_list)
        table.insert_or_assign(key, value);

    std::ofstream file(filepath);

    if (!file) return 1;
    file << toml_table_doc << std::endl;
    return file.good() ? 0 : 1;
}

const std::string &Tablet::get(
    const std::string_view &key
) const {
    return values_list.at(std::string(key));
}

void Tablet::set(
    const std::string &key,
    const std::string &value
) {
    values_list.insert_or_assign(std::move(key), std::move(value));
}
