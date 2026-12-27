#ifndef SML_H
#define SML_H

#ifndef MEMORY_SIZE
#define MEMORY_SIZE 1000
#endif
#ifndef MAX_RIGA
#define MAX_RIGA 256
#endif
// OPCODES
#include "opcode.h"

//-----------------------------
// FLAGS
#define OVERF    -1
#define ERROR    0
#define WRITEY    1
#define COMPLETE 2

// COLORI
#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define BLUE   "\033[34m"
#define CYAN   "\033[36m"
#define DIM    "\033[2m"

void dump(int accumulator, int instructionCounter, int instructionRegister, int operationCode, int operand, int stateFlag,int EAX, int memory[MEMORY_SIZE]);
void smlFinishChecked(int value, int *stateFlag);
void smlWRITE(int *memory, int operand, int *stateFlag);
void smlPRINT(int memory[], int operand, int *stateFlag);
void smlNewline(int *stateFlag);
void smlLoad(int *accumulator, int memory[], int operand, int *stateFlag);
void smlLoadEAX(int *EAX, int memory[], int operand, int *stateFlag);
void smlStoreEAX(int *EAX, int memory[], int operand, int *stateFlag);
void smlStore(int *accumulator, int memory[], int operand, int *stateFlag);
void smlAdd(int *accumulator, int memory[], int operand, int *stateFlag);
void smlAddFloat(int *accumulator, int *EAX, int *stateFlag);
void smlSubtract(int *accumulator, int memory[], int operand, int *stateFlag);
void smlSubtractFloat(int *accumulator, int *EAX, int *stateFlag);
void smlDivide(int *accumulator, int memory[], int operand, int *stateFlag);
void smlDivideFloat(int *accumulator, int *EAX, int *stateFlag);
void smlMultiply(int *accumulator, int memory[], int operand, int *stateFlag);
void smlMultiplyFloat(int *accumulator, int *EAX, int *stateFlag);
void smlMOD(int *accumulator, int memory[], int operand, int *stateFlag);
void smlPow(int *accumulator, int memory[], int operand, int *stateFlag);
void smlBranch(int *instructionCounter, int operand, int *stateFlag);
void smlBranchNeg(int accumulator, int *instructionCounter, int operand, int *stateFlag);
void smlBranchZero(int accumulator, int *instructionCounter, int operand, int *stateFlag);
void smlWRITEFloat(int memory[], int operand, int *stateFlag);
void smlPRINTFloat(int memory[], int operand, int *stateFlag);
void smlHalt(int accumulator, int instructionCounter, int instructionRegister, int operationCode, int operand, int stateFlag, int EAX, int memory[]);

#endif
