#pragma once

char*	readStringFromCompressedFile(FILE* fp, int length, const char* errorMsg);
void	copyToStringFromCompressedFile(FILE* fp, int length, char* dst);
int		readBits(FILE* fp, int numBits);