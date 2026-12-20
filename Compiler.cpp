#include "Library.h"
#include "Flexer.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "Parser.h"
#include "BackEnd.h"

void DumpingFlex(Flex *data);

int main()
{
    Flex data = {};
    Flexer(&data);
    DumpingFlex(&data);
    Forest tree = {};
    TreeInit(&tree);
    RecursiveSpusk(&tree, &data);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    BackEnding(&tree, tree.root);
    return 0;
}

void DumpingFlex(Flex *data)
{
    GONDON(data)

    for (size_t i = 0; i < data->lex_list_size; i++) {
        switch(data->lex_list[i]->type) {
            case OP_ADD: printf("%s", data->lex_list[i]->value.name); break;
            case OP_SUB: printf("%s", data->lex_list[i]->value.name); break;
            case OP_MUL: printf("%s", data->lex_list[i]->value.name); break;
            case OP_DIV: printf("%s", data->lex_list[i]->value.name); break;
            case NUM: printf("%lg", data->lex_list[i]->value.number); break;
            case VAR: printf("%s", data->lex_list[i]->value.name); break;
            case IF: printf("%s", data->lex_list[i]->value.name); break;
            case GET: printf("%s", data->lex_list[i]->value.name); break;
            case ELSE: printf("%s", data->lex_list[i]->value.name); break;
            case LBRACK: printf("%s", data->lex_list[i]->value.name); break;
            case RBRACK: printf("%s", data->lex_list[i]->value.name); break;
            case EQUAL: printf("%s", data->lex_list[i]->value.name); break;
            case OP:    printf("%s", data->lex_list[i]->value.name); break;
            case LBODY: printf("%s", data->lex_list[i]->value.name); break;
            case RBODY: printf("%s", data->lex_list[i]->value.name); break;
            case SQR: printf("%s", data->lex_list[i]->value.name); break;
            case END: printf("%s", data->lex_list[i]->value.name); break;
            default: printf("ERR2");
        }
        printf(" ");
    }
    printf("\n");
}