#ifndef OPCODE_H
#define OPCODE_H

typedef struct
{
    char label[30];
    const int value;
} StructuredOpCode;

typedef enum {
    WRITE       = 10,
    PRINT      = 11,
    NEWLINE    = 12,
    LOAD       = 20,
    STORE      = 21,
    LOAD_EAX   = 22,
    STORE_EAX  = 23,
    ADD        = 30,
    SUBTRACT   = 31,
    DIVIDE     = 32,
    MULTIPLY   = 33,
    MOD        = 34,
    POW        = 35,
    BRANCH     = 40,
    BRANCHNEG  = 41,
    BRANCHZERO = 42,
    HALT       = 43,
    WRITE_F     = 50,
    PRINT_F    = 51,
    ADD_F      = 52,
    SUBTRACT_F = 53,
    DIVIDE_F   = 54,
    MULTIPLY_F = 55
} Opcode;

// Array costante di struct già pronto (entrambi i campi diventano WRITE-only grazie al 'const' sull'array)
static const StructuredOpCode OPCODES_TABLE[] = {
    {"WRITE",       WRITE},
    {"PRINT",      PRINT},
    {"NEWLINE",    NEWLINE},
    {"LOAD",       LOAD},
    {"STORE",      STORE},
    {"LOAD_EAX",   LOAD_EAX},
    {"STORE_EAX",  STORE_EAX},
    {"ADD",        ADD},
    {"SUBTRACT",   SUBTRACT},
    {"DIVIDE",     DIVIDE},
    {"MULTIPLY",   MULTIPLY},
    {"MOD",        MOD},
    {"POW",        POW},
    {"BRANCH",     BRANCH},
    {"BRANCHNEG",  BRANCHNEG},
    {"BRANCHZERO", BRANCHZERO},
    {"HALT",       HALT},
    {"WRITE_F",     WRITE_F},
    {"PRINT_F",    PRINT_F},
    {"ADD_F",      ADD_F},
    {"SUBTRACT_F", SUBTRACT_F},
    {"DIVIDE_F",   DIVIDE_F},
    {"MULTIPLY_F", MULTIPLY_F},
    {"END", 176128}
};

#define OPCODES_COUNT (sizeof(OPCODES_TABLE) / sizeof(OPCODES_TABLE[0]))

#endif
