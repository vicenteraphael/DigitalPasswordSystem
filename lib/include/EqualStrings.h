#ifndef EQUALSTRINGS_H
#define EQUALSTRINGS_H

#include <string.h>

inline bool equalStrings(const char* s1, const char *s2) {
    return strcmp(s1, s2) == 0;
}


#endif