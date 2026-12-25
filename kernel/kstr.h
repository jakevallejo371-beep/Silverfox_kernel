#ifndef KSTR_H
#define KSTR_H

#include <stdbool.h>
#include "config.h"

// Translation & Formatting blueprints
char* int_to_str(int num);
int str_to_int(const char *str);

// Memory & Validation blueprints
bool strcmp(const char* string1, const char* string2);
void strcpy(char* destination, const char* source);
int strlen(char* str);
bool strinr(char* str, int capacity, int position, char c);

#endif // KSTR_H
