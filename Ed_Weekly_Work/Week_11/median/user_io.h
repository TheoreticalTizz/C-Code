/**
 @file user_io.h
 @brief Functions dealing with user input, checking, and parsing
 */

#ifndef USER_IO_H
#define USER_IO_H

#include <stddef.h>

#define MAX_STR_LEN 1024                 ///< Size of the input buffer, including '\n' and '\0'
#define MAX_ARRAY_LEN (MAX_STR_LEN / 2)  ///< Most numbers a full line can hold ("1 1 1 ...")

/**
 @brief Reads one line from stdin into str, without the trailing newline
 @param str The buffer to save the line into
 @param n Size of the buffer
 @retval str on success, or NULL on end of input, a read error, or a line too long for the buffer
 @note If the line is too long, the rest of it is read and thrown away so the next read starts on a fresh line.
 */
char* getl(char str[], size_t n);

/**
 @brief Converts a string of whitespace separated numbers into an array of doubles
 @param str The input string (it is modified by strtok)
 @param array The array to save the numbers into, which must hold MAX_ARRAY_LEN elements
 @param n Where to save the number of elements found
 @retval 0 on success, or 1 if the input is invalid (bad characters, a malformed number, no numbers, or too many numbers)
 */
int getArrayFromStr(char str[], double array[], size_t *n);

#endif
