#include "../include/translater.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int translateLanguage(char buffer[], char riga[])
{
    char line[256];
    char fileOpCode[3];  // NN+/0
    char fileAddress[4]; // AAA+/0
    char newLine[6];
    int code = 0;
    strcpy(line, riga);

    char *stringOpCode = strtok(line, " ");
    char *stringMemAdr = strtok(NULL, " ");

    // Cerco l' OPCODE
    for (size_t i = 0; i < OPCODES_COUNT; i++)
    {
        if (!strcmp(stringOpCode, OPCODES_TABLE[i].label))
        {
            code = OPCODES_TABLE[i].value;
            break;
        }
    }

    if (code == 0)
    {
        return 0;
    }

    // DA DECIMALE a HEX in due cifre
    DectoHex(fileOpCode, code);

    // FORMATTO ADDRESS da es 5 a 005
    if (stringMemAdr != NULL)
    {
        int adr = atoi(stringMemAdr);
        formatMemoryAddres(fileAddress, adr);
    }
    else
    {
        strcpy(fileAddress, "000");
    }

    // Unisco stringhe
    snprintf(newLine, sizeof(newLine), "%s%s", fileOpCode, fileAddress);

    printf("%s\n", newLine);
    snprintf(buffer, sizeof(buffer), "%s\n", newLine);
    return 1;
}