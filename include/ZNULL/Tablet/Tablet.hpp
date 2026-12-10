#pragma once

#include <filesystem>
#include <string>
#include <toml++/impl/node.hpp>
#include <unordered_map>
#include <vector>

#include <toml++/impl/parse_error.hpp>
#include <toml++/impl/parser.hpp>
#include <toml++/impl/table.hpp>

namespace ZNull {

class Tablet {
  protected:
    struct Option {
        std::string name;
        std::string fallback;
    };

    std::filesystem::path filepath;
    std::string           table_name;

    std::vector<Option>                          option_list;
    std::unordered_map<std::string, std::string> values_list;

    toml::table toml_table_doc;

  public:
    Tablet(
        std::string           table_name,
        std::filesystem::path filepath,
        std::vector<Option>   option_list
    ) :
        table_name(std::move(table_name)), filepath(std::move(filepath)),
        option_list(std::move(option_list)) {}

    virtual ~Tablet() = default;

    int readToml();
    int writeToml();

    const std::string &get(
        const std::string_view &key
    ) const;
    void set(
        const std::string &key,
        const std::string &value
    );

    const std::vector<Option> &get_option_list() const { return option_list; }
};

}; // namespace ZNull
