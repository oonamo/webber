#ifndef _CONFIG_H
#define _CONFIG_H

#include "defaults.h"
#include "parser/parser.h"
#include <any>
#include <stdexcept>
#include <unordered_map>
#include <variant>

class Config
{
public:
    Config(const std::string &config_path);

    template <typename T> T GetValue(std::string key)
    {
        std::cout << "Getting " << key << std::endl;
        auto parsed_value = this->parser.GetValue<T>(key);
        if (std::holds_alternative<Parser::Error>(parsed_value))
        {
            return std::any_cast<T>(defaults.at(key));
        }

        try
        {
            if (std::holds_alternative<T>(parsed_value))
            {
                return std::get<T>(parsed_value);
            }
            return std::any_cast<T>(parsed_value);
        }
        catch (const std::bad_any_cast &err)
        {
            throw(err);
        }
    };

private:
    Parser parser;
};

#endif
