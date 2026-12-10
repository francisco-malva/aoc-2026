#include <stddef.h>
#include <string.h>

const char ALLOWED_CHARS[] = "roygbv";

int GetCharIndex(char c) {
    for (int i = 0; i < sizeof(ALLOWED_CHARS) - 1; i++) {
        if (ALLOWED_CHARS[i] == c) {
            return i;
        }
    }
    assert(0 && "Character not allowed");
    return -1;
}

void GetShortestEncoding(const char* input, const char* output) {
    size_t inputLength = strlen(input);


    char ocurringChars[sizeof(ALLOWED_CHARS)] = {0};
    
    for (size_t i = 0; i < inputLength; i++) {
        if(input[i] == '?') { continue; }
        

        size_t ocurringCharsLength = strlen(ocurringChars);
        for(size_t j = 0; j < ocurringCharsLength; j++) {
            if (ocurringChars[j] == input[i]) {
                goto noadd;
            }
        }

        ocurringChars[ocurringCharsLength] = input[i];
        ocurringChars[ocurringCharsLength + 1] = '\0';


        noadd: ;
    }

    size_t minCodeSize = strlen(ocurringChars);


    for(size_t i = minCodeSize; i < inputLength; i++) 
    {
    }

}