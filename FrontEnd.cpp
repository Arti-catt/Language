#include "Library.h"
#include "Tree.h"
#include "Parser.h"

const char *TREE_OUT = "Tree.txt";

void DumpingFlex(Flex *data);
void SaveTree(Forest *tree);
void RecSave(Forest *tree, Node *node, FILE *file_out);

int main()
{
    Flex data = {};
    Flexer(&data);
    // DumpingFlex(&data);
    Forest tree = {};
    TreeInit(&tree);
    RecursiveSpusk(&tree, &data);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    SaveTree(&tree);
    return 0;
}

void SaveTree(Forest *tree)
{
    GONDON(tree)
    FILE *tree_out = fopen(TREE_OUT, "w");
    GONDON(tree_out)
    RecSave(tree, tree->root, tree_out);
    fclose(tree_out);
}

void RecSave(Forest *tree, Node *node, FILE *file_out)
{
    GONDON(tree)
    if (node == NULL) {
        fprintf(file_out, "nil ");
        return;
    }
    (node->type == NUM) ? fprintf(file_out, "( %lg ", node->value.number) : fprintf(file_out, "( %s ", node->value.name);
    RecSave(tree, node->left, file_out);
    RecSave(tree, node->right, file_out);
    fprintf(file_out, ") ");
}

void DumpingFlex(Flex *data)    // Dumping in line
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
            case OUTPUT: printf("%s", data->lex_list[i]->value.name); break;
            case END: printf("%s", data->lex_list[i]->value.name); break;
            default: printf("ERR2");
        }
        printf(" ");
    }
    printf("\n");
}