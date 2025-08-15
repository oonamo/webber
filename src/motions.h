#ifndef _MOTIONS_H
#define _MOTIONS_H

#include <string>

enum Motions
{
    DEL_CWORD,
};


size_t find_beginning_cword_or_prev(std::string& str, size_t pos);
size_t find_beginning_next_word(std::string& str, size_t pos);

void dcword(std::string& str, size_t pos, size_t cursor_pos);

#endif
