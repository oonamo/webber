#include "config.h"
#include "parser/parser.h"
#include <algorithm>
#include <stdexcept>

Config::Config(const std::string &config_path) : parser(config_path)
{
    auto ret = parser.Start();
    if (ret.has_value())
    {
        throw std::runtime_error("Could not open config file");
    }
}

#ifdef _WIN32
#define _CONFIG_ENV_NAME "LOCALAPPDATA"
#else
#error Unsupported. Add suport by adding the appropiate env var
#endif

#define _CONFIG_NAME "config.conf"
#define _CONFIG_FOLDER "Webber"

std::string Config::GetConfigPath()
{
#ifdef WEBBER_USE_DEV_PATHS
    return std::string(WEBBER_DEV_CONFIG_FILE);
#else
    std::string config_path;
    const char *envvar = std::getenv(_CONFIG_ENV_NAME);
    if (!envvar)
    {
        std::cerr << "ENVIROMENT " << _CONFIG_ENV_NAME
                  << " DNE for some reason??" << std::endl;
        std::exit(1);
    }
    config_path = envvar;

#ifdef _WIN32
    std::replace(config_path.begin(), config_path.end(), '\\', '/');
#endif

    config_path.append("/" _CONFIG_FOLDER "/" _CONFIG_NAME);

    return config_path;
#endif
}

#undef _CONFIG_ENV_NAME
#undef _CONFIG_NAME
