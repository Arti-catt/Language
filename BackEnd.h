#include "Library.h"
#include "VM_Libs_Enums.h"
#ifndef TREE_H
    #include "Tree.h"
#endif

struct Var {
    const char *name;
    unsigned long hash;
    const char *reg;
};

struct BackEnd {
    FILE *file_out;
    size_t p;
    Var *var_list[NUMBER_REGISTERS];
    size_t label_count;
};

void BackEnding(Forest *tree, Node *node);;