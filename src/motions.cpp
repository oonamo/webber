#include "motions.h"

size_t find_beginning_cword_or_prev(std::string &str, size_t pos)
{
    size_t end = pos;
    end = str.find_last_of(' ', pos - 2);
    if (end == std::string::npos)
    {
        return std::string::npos;
    }

    return end + 1;
}

size_t find_beginning_next_word(std::string &str, size_t pos)
{
    size_t start = pos;
    start = str.find(' ', pos);
    if (start == std::string::npos)
    {
        return std::string::npos;
    }

    return start;
}

void dcword(std::string &str, size_t pos, size_t cursor_pos) {}
