#ifndef _PARSER_H
#define _PARSER_H

#include "raylib.h"
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <variant>

using KeyVariant = std::optional<std::variant<Color, int, float, std::string>>;

class Parser
{
public:
    enum Error
    {
        // File errors
        FILE_NOT_FOUND,

        // Value errors
        VALUE_NOT_SET,
        VALUE_NOT_EXPECTED_VARIANT,

        // Type errors
        TYPE_UNKNOWN
    };
    Parser(std::string file_path);
    std::optional<Error> Start();
    std::optional<std::string> GetRawValue(std::string key);

    static Color HexToColor(const std::string& hex_string);

    template <typename T> std::variant<T, Error> GetValue(std::string key)
    {
        auto raw_value = this->GetRawValue(key);
        if (!raw_value.has_value())
        {
            return Parser::Error::VALUE_NOT_SET;
        }

        std::string value = Parser::remove_quotes(raw_value.value());
        std::cout << "value = " << value << std::endl;

        if constexpr (std::is_same_v<T, std::string>)
        {
            std::cout << "returning value" << std::endl;
            return value;
        }
        else if constexpr (std::is_same_v<T, Color>)
        {
            std::cout << "Converting to Color struct!" << std::endl;
            std::cout << "value = " << value << std::endl;
            Color ret = Parser::HexToColor(value);
            std::cout << "Done!" << std::endl;
            return ret;
        }
        else if constexpr (std::is_same_v<T, int>)
        {
            return std::stoi(value);
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            return std::stof(value);
        }

        return Parser::Error::TYPE_UNKNOWN;
    }

    template <typename T> T GetValue(std::string key, T default_val)
    {
        auto value = this->GetValue<T>(key);
        if (std::holds_alternative<Parser::Error>(value))
        {
            return default_val;
        }

        T retval;
        try
        {
            retval = std::get<T>(value);
        }
        catch (std::bad_variant_access const &ex)
        {
            std::cerr << ex.what() << std::endl;
            retval = default_val;
        }

        return retval;
    }

private:
    std::unordered_map<std::string, std::string> map;
    std::optional<Error> parse_file();

    static std::string remove_quotes(std::string str)
    {
        std::string unquoted = str;
        if (str.find("\"") != std::string::npos)
        {
            std::stringstream quoted(str);
            quoted >> std::quoted(unquoted);
        }

        return unquoted;
    }

    std::string file;
    bool is_parsed = false;
};

#endif
