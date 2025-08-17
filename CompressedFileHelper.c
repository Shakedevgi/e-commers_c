#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "CompressedFileHelper.h"
#include "General.h"

//deep copy
void copyToStringFromCompressedFile(FILE* fp, int length, char* dst)
{
    char* str = (char*)malloc(length + 1); // +1 for null terminator
    if (!str) {
        perror("Failed to allocate memory");
        return NULL;
    }
    if (fread(str, 1, length, fp) != length) {
        free(str);
        return NULL;
    }

    for (int i = 0; i < length; i++)
    {
        dst[i] = str[i];
    }

    dst[length] = '\0'; // Null-terminate the string
    return str;
}

char* readStringFromCompressedFile(FILE* fp, int length, const char* errorMsg)
{
    char* str = (char*)malloc(length + 1); // +1 for null terminator
    if (!str) {
        perror("Failed to allocate memory");
        return NULL;
    }
    if (fread(str, 1, length, fp) != length) {
        free(str);
        perror(errorMsg);
        return NULL;
    }
    str[length] = '\0'; // Null-terminate the string
    return str;
}

// Helper function to readup to 8 bits from a file
int readBits(FILE* fp, int numBits) {
    static unsigned char buffer = 0;
    static int bitsRemaining = 0;
    int result = 0;

    for (int i = 0; i < numBits; i++) {
        if (bitsRemaining == 0) {
            fread(&buffer, 1, 1, fp); // Read the next byte
            bitsRemaining = 8;
        }

        result = (result << 1) | (buffer >> 7); // Extract the most significant bit
        buffer <<= 1; // Shift the buffer to process the next bit
        bitsRemaining--;
    }

    return result;
}