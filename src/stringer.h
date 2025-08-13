#ifndef _STRINGER_H
#define _STRINGER_H

#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
  bool isAllocated;
  size_t len;
  size_t capacity;
  char* rawstr;
} String;

/**
 * @brief Creates String from a C string
 *
 * @param rawstring string to convert
 * @return String object with data holding original string
 */
String* StringFromRaw(char* rawstring);

/**
 * @brief Creates a string given a capacity
 *
 * @param capacity Amount of bytes to reserve
 * @return String object
 */
String* StringWithCapacity(size_t capacity);

/**
 * @brief Destroys string object
 *
 * @param string String object
 */
void StringDestroy(String* string);

/**
 * @brief Allocates space on the heap for capacity bytes
 *
 * @param string String object
 * @param capacity amount of bytes to reserve
 */
void StringReserve(String* string, size_t capacity);

/**
 * @brief Appends C string to String
 *
 * @param dest String object to add
 * @param source Raw C string
 */
void StringAppendRaw(String* dest, char* source);

/**
 * @brief Appends String object to dest object
 *
 * @param dest Destination String object
 * @param source Source String object
 */
void StringAppend(String* dest, String* source);

/**
 * @brief Appends char to String object
 *
 * @param dest Destination String object
 * @param c character to append
 */
void StringAppendChar(String* dest, char c);

/**
 * @brief Pop the last character of the String
 *
 * @param string String to pop
 * @return the popped character
 */
char StringPop(String* string);

/**
 * @brief Checks if string is empty
 *
 * @param string String object
 * @return true if the string is empty
 */
bool StringIsEmpty(String* string);

#endif
