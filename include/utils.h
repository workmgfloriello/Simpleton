#ifndef UTILS_H
#define UTILS_H

int HextoDec(char *hexNum, int length);
void checkOverflow(int result, int *stateFlag);
void isInteger(float n, int *stateFlag);
float memIntToFloat(int n);
int floatToMemInt(float f, int *stateFlag);
int checkParameter(int argc, const char *argv[]);
void DectoHex(char buffer[], int value);
void formatMemoryAddres(char buffer[], int value);
#endif
