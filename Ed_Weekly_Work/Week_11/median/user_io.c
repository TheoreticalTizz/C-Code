/**
 @file user_io.c
 @brief This file contains functions dealing with user input, checking, and parsing.
 @author Placeholder
 @date xx/xx/xxxx
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "user_io.h"

#define SEPARATORS " \t\r\n\v\f"   ///< Whitespace allowed between numbers

/**
 @brief Function that takes in a string and checks if they are valid numerical characters
 @note This includes '-', '.' and ' '
 @param str The input string
 @retval 1(true) or 0(false)
 @note This is an internal function of user_io.c, hence why the declaration is in user_io.c rather than user_io.h. It is hidden from the rest of the program as it may not be designed to be used outside of this file.
*/
static int hasValidChars_str(char str[]){

	for(size_t i = 0; str[i] != '\0'; i++){
		unsigned char c = (unsigned char)str[i];
		if(!isdigit(c) && c != '-' && c != '.' && strchr(SEPARATORS, c) == NULL){
			return 0;
		}
	}
	return 1;
	
}

/*	********************************************************************************
	********************************************************************************
	******************************************************************************** */

char* getl(char str[], size_t n){
	
	if(fgets(str, (int)n, stdin) == NULL){
		return NULL;
	}

	size_t len = strlen(str);
	if(len > 0 && str[len - 1] == '\n'){
		str[len - 1] = '\0';
		return str;
	}

	// No newline: either the last line had none (end of input), or it didn't fit
	if(feof(stdin)){
		return str;
	}
	int c;
	while((c = getchar()) != '\n' && c != EOF){
		// Throw away the rest of the line
	}
	return NULL;
	
}

/*	********************************************************************************
	********************************************************************************
	******************************************************************************** */

int getArrayFromStr(char str[], double array[], size_t *n){
	
	if(!hasValidChars_str(str)) return 1; // Found invalid characters, so input is invalid
	
	*n = 0;
	for(char *token = strtok(str, SEPARATORS); token != NULL; token = strtok(NULL, SEPARATORS)){
		if(*n == MAX_ARRAY_LEN) return 1; // Too many numbers

		char *end;
		array[*n] = strtod(token, &end);
		if(end == token || *end != '\0') return 1; // Not a whole number, e.g. "-", ".", "1-2" or "1.2.3"
		(*n)++;
	}

	if(*n == 0) return 1; // Empty input
	return 0;
}
