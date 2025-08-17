#include "parser.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <variant>

Color Parser::HexToColor(const std::string &hex_string)
{
    std::cout << "hex string =" << hex_string << std::endl;
    std::string cpy = hex_string;
    if (cpy.at(0) == '#')
    {
        cpy.erase(0, 1);
    }
    std::cout << "str= '" << cpy << "'" << std::endl;

    Color c;

    unsigned int hex_code = std::stoi(cpy.c_str(), nullptr, 16);
    std::cout << "hex=" << std::hex << hex_code << std::dec << std::endl;

    c.r = (unsigned char)((hex_code >> 16) & 0xFF);
    c.g = (unsigned char)((hex_code >> 8) & 0xFF);
    c.b = (unsigned char)((hex_code) & 0xFF);
    c.a = (unsigned char)0xFF;

    return c;
}

Parser::Parser(std::string file_path) : file(file_path) {}
std::optional<Parser::Error> Parser::Start()
{
    auto retval = this->parse_file();
    if (retval.has_value())
    {
        this->is_parsed = false;
    }

    return retval;
}

std::optional<Parser::Error> Parser::parse_file()
{
    std::ifstream config_file(this->file);
    if (!config_file.good())
    {
        return Parser::Error::FILE_NOT_FOUND;
    }

    std::string key;
    std::string value;
    std::string _unused_assignment;
    _unused_assignment.reserve(1);
    while (!config_file.eof() &&
           config_file >> key >> _unused_assignment >> value)
    {
        this->map[key] = value;
    }

    return {};
}

std::optional<std::string> Parser::GetRawValue(std::string key)
{
    if (this->map.contains(key))
    {
        return this->map[key];
    }
    return {};
}
