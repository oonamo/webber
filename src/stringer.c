#include "stringer.h"
#include <string.h>

#ifdef __cplusplus
#define restrict
#endif

static void _concatfast(char *restrict s1, const char *restrict s2, size_t n,
                        size_t start)
{
    size_t count = 0;
    while (++count <= *s2)
    {
        *(s1 + start + count) = *s2++;
    }
}

// UNSAFE
// Assumes programmer has average iq (not true)
static void _StringCatFast(String *string, const char *restrict source,
                           size_t len)
{
    if (string->capacity < len + string->len)
    {
        StringReserve(string, string->len + len + 1);
    }
    _concatfast(string->rawstr, source, len, string->len - 1);
    string->len += len;
    string->rawstr[string->len] = '\0';
}

static inline bool StringIsNullTerminates(String *string)
{
    return (string->isAllocated && string->rawstr[string->len] == '\0');
}

String *StringFromRaw(char *rawstring)
{
    size_t rawlen = strlen(rawstring);
    String *str = malloc(sizeof(String));

    str->rawstr = malloc(sizeof(char) * (rawlen + 1));
    str->len = rawlen;
    str->capacity = rawlen;
    str->isAllocated = true;

    for (size_t i = 0; i < rawlen; i++)
    {
        str->rawstr[i] = rawstring[i];
    }

    return str;
}

String *StringWithCapacity(size_t capacity)
{
    String *str = malloc(sizeof(String));
    str->rawstr = malloc(sizeof(char) * (capacity + 1));
    str->len = 0;
    str->isAllocated = true;
    str->rawstr[0] = '\0';

    return str;
}

void StringDestroy(String *string)
{
    if (string == NULL)
    {
        return;
    }

    if (string->isAllocated && string->rawstr != NULL)
    {
        free(string->rawstr);
    }

    free(string);
}

void StringReserve(String *string, size_t capacity)
{
    if (string == NULL)
    {
        return;
    }

    // TODO: Determine whether to allow for deallocation
    if (capacity > string->capacity)
    {
        string->rawstr = realloc(string->rawstr, capacity);
        string->rawstr[string->len] = '\0';
    }
}

void StringAppendRaw(String *dest, char *source)
{
    if (dest == NULL)
    {
        return;
    }
    size_t source_len = strlen(source);
    _StringCatFast(dest, source, source_len);
}

void StringAppend(String *dest, String *source)
{
    if (source->len > dest->capacity)
    {
        StringReserve(dest, source->len + 1);
    }

    _StringCatFast(dest, source->rawstr, source->len);
}

void StringAppendChar(String *dest, char c)
{
    if (dest->capacity < dest->len + 2)
    {
        StringReserve(dest, dest->len + 2);
    }
    dest->rawstr[dest->len++] = c;
    dest->rawstr[dest->len] = '\0';
}

char StringPop(String *string)
{
    if (string->len == 0)
    {
        return '\0';
    }

    char popped;
    while (string->len != 0 && popped == '\0')
    {
        popped = string->rawstr[--string->len];
    }
    string->rawstr[string->len] = '\0';

    return popped;
}

bool StringIsEmpty(String *string)
{
    if (string->len == 0)
    {
        return true;
    }

    for (size_t i = 0; i < string->len; i++)
    {
        if (string->rawstr[i] != '\0')
        {
            return false;
        }
    }

    return true;
}
