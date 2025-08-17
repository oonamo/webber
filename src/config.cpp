#include "config.h"
#include "defaults.h"
#include "parser/parser.h"
#include <stdexcept>

Config::Config(const std::string &config_path) : parser(config_path)
{
    auto ret = parser.Start();
    if (ret.has_value())
    {
        throw std::runtime_error("Could not open config file");
    }
}
