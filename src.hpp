#pragma once //include guard

#undef strtok

char *strtok(char * __restrict str, const char * __restrict delim);


char *strtok(char * __restrict str, const char * __restrict delim) {
    static char *last_str = nullptr;
    if (str != nullptr) {
        last_str = str;
    }
    if (last_str == nullptr) {
        return nullptr;
    }

    // Skip leading delimiters
    char *s = last_str;
    while (*s != '\0') {
        bool is_delim = false;
        const char *d = delim;
        while (*d != '\0') {
            if (*s == *d) {
                is_delim = true;
                break;
            }
            d++;
        }
        if (!is_delim) {
            break;
        }
        s++;
    }

    if (*s == '\0') {
        last_str = s;
        return nullptr;
    }

    char *token_start = s;

    // Find end of token
    while (*s != '\0') {
        bool is_delim = false;
        const char *d = delim;
        while (*d != '\0') {
            if (*s == *d) {
                is_delim = true;
                break;
            }
            d++;
        }
        if (is_delim) {
            *s = '\0';
            last_str = s + 1;
            return token_start;
        }
        s++;
    }

    last_str = s;
    return token_start;
}


