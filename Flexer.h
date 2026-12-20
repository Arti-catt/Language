#include "Library.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#define FLEXER_H

enum States {
    NON_FINDED = -3,
    SPACE = -2,
    COMM  = -1,
};

struct Key {
    const char *word;
    int type;
};

struct Flex {
    char *p;
    char *buffer;
    size_t buff_size;

    size_t lex_p;
    Node **lex_list;
    size_t lex_list_size;

    size_t key_list_size;
    Key *key_list;
};

void Flexer(Flex *data);