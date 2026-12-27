#include <stdio.h>
#include <string.h>
#include "sml.h"
#include "utils.h"
#include "translater.h"

void welcome(void);
void loadProgram(int *memory, const char *fileName);
void instructionCycle(int *accumulator, int *instructionCounter, int *instructionRegister, int *operationCode, int *operand, int *stateFlag, int *EAX, int *memory);
int traslate(char *argv[], int rename, char *generatedFileName, size_t maxLen);

int main(int argc, char *argv[])
{
    int check = checkParameter(argc, (const char **)argv);
    if (check <= 0)
    {
        puts("Errore nel file o nei parametri");
        printf("Uso:\n"
               "  %s <programma.mspl>\n"
               "  %s <programma.spl>\n"
               "  %s <programma.spl> <percorso_output_senza_estensione> [-e]\n",
               argv[0], argv[0], argv[0]);
        return 1;
    }

    int memory[MEMORY_SIZE] = {0};

    // REGISTERS
    int accumulator = 0;         // Accumulatore
    int instructionCounter = 0;  // Locazione di memoria dell'istruzione corrente
    int instructionRegister = 0; // Istruzione correntemente in esecuzione
    int operationCode = 0;       // Codice operativo (prime 2 cifre)
    int operand = 0;             // Indirizzo di memoria (ultime 3 cifre)
    int stateFlag = WRITEY;      // Flag di stato
    int EAX = 0;                 // Extended Accumulator Register

    // Caso 1: Esecuzione diretta di un file .mspl
    if (check == 1)
    {
        welcome();
        loadProgram(memory, argv[1]);
        instructionCycle(&accumulator, &instructionCounter, &instructionRegister, &operationCode, &operand, &stateFlag, &EAX, memory);
        return 0;
    }

    // Casi 2, 3, 4: Traduzione da .spl a .mspl (con eventuale rinomina ed esecuzione -e)
    if (check == 2 || check == 3 || check == 4)
    {
        char generatedFile[256];
        int rename = (check == 3 || check == 4) ? 1 : 0;

        if (!traslate(argv, rename, generatedFile, sizeof(generatedFile)))
        {
            return 1;
        }

        // Caso 4 (-e): Esegue subito il file appena tradotto
        if (check == 4)
        {
            welcome();
            loadProgram(memory, generatedFile);
            instructionCycle(&accumulator, &instructionCounter, &instructionRegister, &operationCode, &operand, &stateFlag, &EAX, memory);
        }
        return 0;
    }

    return 0;
}

void welcome(void)
{
    printf("\n*** Welcome to Simpletron! ***\n"
           "*** Please enter your program one instruction ***\n"
           "*** (or data word) at a time. I will type the ***\n"
           "*** location number and a question mark (?).  ***\n"
           "*** You then type the word for that location. ***\n"
           "*** Type the sentinel -99999 to stop entering ***\n"
           "*** your program. ***\n");
}

void loadProgram(int *memory, const char *fileName)
{
    int memoryIndex = 0;
    printf("\n*** Loading program %s ***\n", fileName);

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL)
    {
        puts("Errore nell'apertura del file");
        return;
    }

    char riga[MAX_RIGA];

    while (fgets(riga, sizeof(riga), fp) != NULL)
    {
        // Rimuove \n e \r
        riga[strcspn(riga, "\r\n")] = '\0';

        // Salta righe vuote o commenti
        if (riga[0] == '\0' || (riga[0] == '/' && riga[1] == '/'))
            continue;

        printf("[%03d] => %s\n", memoryIndex, riga);

        // Primi due caratteri da HEX a DEC (con terminatore '\0')
        char opCodeString[3] = {riga[0], riga[1], '\0'};
        int opCode = HextoDec(opCodeString, 2);

        // Ultimi tre caratteri da HEX a DEC (con terminatore '\0')
        char operandString[4] = {riga[2], riga[3], riga[4], '\0'};
        int operandCode = HextoDec(operandString, 3);

        int number = (opCode * 1000) + operandCode;

        if (number == -999999)
            break;

        if (memoryIndex >= MEMORY_SIZE)
        {
            puts("Errore: memoria esaurita durante il caricamento");
            break;
        }

        memory[memoryIndex] = number;
        memoryIndex++;
    }

    if (ferror(fp))
    {
        puts("Errore durante la lettura del file");
    }

    fclose(fp);
    printf("*** Program loading completed ***\n*** Program execution begins ***\n");
}

void instructionCycle(int *accumulator, int *instructionCounter, int *instructionRegister, int *operationCode, int *operand, int *stateFlag, int *EAX, int *memory)
{
    while (1)
    {
        *instructionRegister = memory[*instructionCounter];
        (*instructionCounter)++;

        *operationCode = *instructionRegister / 1000;
        *operand = *instructionRegister % 1000;

        *stateFlag = WRITEY;

        switch (*operationCode)
        {
        case WRITE:
            smlWRITE(memory, *operand, stateFlag);
            break;

        case PRINT:
            smlPRINT(memory, *operand, stateFlag);
            break;

        case NEWLINE:
            smlNewline(stateFlag);
            break;

        case LOAD:
            smlLoad(accumulator, memory, *operand, stateFlag);
            break;

        case LOAD_EAX:
            smlLoadEAX(EAX, memory, *operand, stateFlag);
            break;

        case STORE_EAX:
            smlStoreEAX(EAX, memory, *operand, stateFlag);
            break;

        case STORE:
            smlStore(accumulator, memory, *operand, stateFlag);
            break;

        case ADD:
            smlAdd(accumulator, memory, *operand, stateFlag);
            break;

        case ADD_F:
            smlAddFloat(accumulator, EAX, stateFlag);
            break;

        case SUBTRACT:
            smlSubtract(accumulator, memory, *operand, stateFlag);
            break;

        case SUBTRACT_F:
            smlSubtractFloat(accumulator, EAX, stateFlag);
            break;

        case DIVIDE:
            smlDivide(accumulator, memory, *operand, stateFlag);
            break;

        case DIVIDE_F:
            smlDivideFloat(accumulator, EAX, stateFlag);
            break;

        case MULTIPLY:
            smlMultiply(accumulator, memory, *operand, stateFlag);
            break;

        case MULTIPLY_F:
            smlMultiplyFloat(accumulator, EAX, stateFlag);
            break;

        case MOD:
            smlMOD(accumulator, memory, *operand, stateFlag);
            break;

        case POW:
            smlPow(accumulator, memory, *operand, stateFlag);
            break;

        case BRANCH:
            smlBranch(instructionCounter, *operand, stateFlag);
            break;

        case BRANCHNEG:
            smlBranchNeg(*accumulator, instructionCounter, *operand, stateFlag);
            break;

        case BRANCHZERO:
            smlBranchZero(*accumulator, instructionCounter, *operand, stateFlag);
            break;

        case WRITE_F:
            smlWRITEFloat(memory, *operand, stateFlag);
            break;

        case PRINT_F:
            smlPRINTFloat(memory, *operand, stateFlag);
            break;

        case HALT:
            *stateFlag = COMPLETE;
            smlHalt(*accumulator, *instructionCounter, *instructionRegister, *operationCode, *operand, *stateFlag, *EAX, memory);
            return;

        default:
            printf(BOLD RED "\n*** [ERROR] Invalid operation code: %d ***\n" RESET, *operationCode);
            *stateFlag = ERROR;
            break;
        }

        if (*stateFlag == WRITEY)
        {
            *stateFlag = COMPLETE;
        }

        if (*stateFlag == ERROR || *stateFlag == OVERF)
        {
            if (*stateFlag == OVERF)
            {
                printf(BOLD RED "\n*** [ERROR] Overflow or underflow: Simpletron execution terminated ***\n" RESET);
            }

            dump(*accumulator, *instructionCounter, *instructionRegister, *operationCode, *operand, *stateFlag, *EAX, memory);
            return;
        }
    }
}

int traslate(char *argv[], int rename, char *generatedFileName, size_t maxLen)
{
    char riga[MAX_RIGA];
    char rigaMachine[MAX_RIGA];
    int check = 0;
    char outputName[256];
    const char *fileName = argv[1];

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL)
    {
        puts("Errore nell'apertura del file sorgente");
        return 0;
    }

    if (!rename)
    {
        strncpy(outputName, fileName, sizeof(outputName) - 1);
        outputName[sizeof(outputName) - 1] = '\0';
        char *punto = strrchr(outputName, '.');
        if (punto != NULL)
        {
            *punto = '\0';
        }
        strncat(outputName, ".mspl", sizeof(outputName) - strlen(outputName) - 1);
    }
    else
    {
        snprintf(outputName, sizeof(outputName), "%s.mspl", argv[2]);
    }

    if (generatedFileName != NULL)
    {
        snprintf(generatedFileName, maxLen, "%s", outputName);
    }

    FILE *outputFile = fopen(outputName, "w");
    if (outputFile == NULL)
    {
        puts("Errore nella creazione del file di output");
        fclose(fp);
        return 0;
    }

    while (fgets(riga, sizeof(riga), fp) != NULL)
    {
        riga[strcspn(riga, "\r\n")] = '\0';

        // Salta righe vuote o commenti
        if (riga[0] == '\0' || (riga[0] == '/' && riga[1] == '/'))
            continue;

        check = translateLanguage(rigaMachine, riga);
        if (!check)
        {
            puts("Errore nella traduzione");
            fclose(fp);
            fclose(outputFile);
            return 0;
        }

        fputs(rigaMachine, outputFile);
    }

    fclose(fp);
    fclose(outputFile);
    printf("Compilazione completata: %s\n", outputName);
    return 1;
}
