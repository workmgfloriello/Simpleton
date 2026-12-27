#include <math.h>
#include <string.h>
#include <stdio.h>
#include "utils.h"

int HextoDec(char *hexNum, int length)
{
    int exp = 0;
    int sum = 0;

    for (int i = length - 1; i >= 0; i--)
    {
        char character = hexNum[i];
        int intCharacter = 0;

        if (character >= '0' && character <= '9')
        {
            intCharacter = character - '0';
        }
        else if (character >= 'A' && character <= 'F')
        {
            intCharacter = character - 'A' + 10;
        }
        else if (character >= 'a' && character <= 'f')
        {
            intCharacter = character - 'a' + 10;
        }
        else
        {
            return -1; // Carattere non valido
        }

        sum += intCharacter * (int)pow(16, exp);
        exp++;
    }

    return sum;
}

void DectoHex(char buffer[3], int value){
    snprintf(buffer, sizeof(buffer), "%02X", value);
}

void checkOverflow(int result, int *stateFlag)
{
    if (result < -99999999 || result > +99999999)
    {
        *stateFlag = -1;
    }
}

void isInteger(float n, int *stateFlag){
    int m = (int)n;
    if(n == m) *stateFlag = 2;
    else *stateFlag = 3;
}

float memIntToFloat(int n){
    int sign = n/10000000;
    int resto = n%10000000;
    int integerPart = resto/1000;
    float fractionarPart = (resto%1000)/1000.0f;

    if(sign == 0){
        return +(integerPart+fractionarPart);
    }else{
        return -(integerPart+fractionarPart);
    }
}

int floatToMemInt(float f, int *stateFlag) {
    int sign = 0;
    if (f < 0.0f) {
        sign = 1;
        f = -f; // Lavora sul valore assoluto
    }

    // Controllo overflow
    if (f > 9999.999f) {
        *stateFlag = -1;
        return -1; // Segnala errore di overflow al simulatore
    }

    int integerPart = (int)f;
    // roundf evita che 12.34 diventando 12.339999 venga troncato a 33
    int fractionalPart = (int)roundf((f - integerPart) * 1000.0f);

    // Gestisce il caso in cui l'arrotondamento porti i decimali a 100 (es. 12.999 -> 13.00)
    if (fractionalPart == 1000) {
        integerPart++;
        fractionalPart = 0;
    }

    return (sign * 10000000) + (integerPart * 1000) + fractionalPart;
}


// Ritorni previsti:
//  0 : Errore di sintassi o estensione non valida
// -1 : Numero di argomenti non supportato
//  1 : ./prog file.mspl
//  2 : ./prog file.spl
//  3 : ./prog file.spl eseguibile
//  4 : ./prog file.spl eseguibile -e
int checkParameter(int argc, const char *argv[]) {
    char *dot;

    if (argc <= 1 || argv == NULL || argv[1] == NULL) {
        return 0;
    }

    // Controllo preliminare sull'estensione di argv[1] (valido per tutti i casi)
    dot = strrchr(argv[1], '.');
    if (dot == NULL || dot == argv[1]) {
        return 0;
    }

    switch (argc) {
        case 2:
            if (strcmp(dot + 1, "mspl") == 0) {
                return 1;
            } else if (strcmp(dot + 1, "spl") == 0) {
                return 2;
            }
            return 0;

        case 3:
            // Esempio: ./prog test.spl eseguibile
            if (strcmp(dot + 1, "spl") == 0 && argv[2] != NULL && strlen(argv[2]) > 0) {
                return 3;
            }
            return 0;

        case 4:
            // Esempio: ./prog test.spl eseguibile -e
            if (strcmp(dot + 1, "spl") == 0 && argv[2] != NULL && argv[3] != NULL) {
                if (strcmp(argv[3], "-e") == 0) {
                    return 4;
                }
            }
            return 0;

        default:
            return -1;
    }
}

void formatMemoryAddres(char buffer[4], int value) {
    // Formatta direttamente 'value' in esadecimale maiuscolo a 3 cifre + '\0'
    snprintf(buffer, 4, "%03X", value);
}
