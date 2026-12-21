#include "Library.h"

#define NUMBER_COMMANDS 24
#define NUMBER_REGISTERS 8

typedef double ParType;

#define RED   "\033[31m"
#define BLUE  "\033[35m"
#define GREEN "\033[1;32m"
#define MASLO "\033[1;37m"
#define RES   "\033[0m"

enum Commands {
    PUSH    =  1,
    ADD     =  2,
    SUB     =  3,
    DIV     =  4,
    MUL     =  5,
    OUT     =  6,
    HLT     =  7,
    PUSHR   =  8,
    POPR    =  9,
    JMP     = 10,
    JA      = 11,
    JAE     = 12,
    JB      = 13,
    JBE     = 14,
    JE      = 15,
    JNE     = 16,
    IN      = 17,
    CALL    = 18,
    RET     = 19,
    SQRT    = 20,
    PUSHM   = 21,
    PUSHMR  = 22,
    POPM    = 23,
    POPMR   = 24,
};

enum Registers {    // FIXME Мало регистров
    AX,
    BX,
    CX,
    DX,
    EX,
    FX,
    GX,
    HX,
};