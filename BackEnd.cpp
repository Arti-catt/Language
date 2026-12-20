#include "Library.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "VM_Libs_Enums.h"

const char *FILE_OUT_NAME = "in.asm";

struct Var {
    const char *name;
    unsigned long hash;
    const char *reg;
};

struct BackEnd {
    FILE *file_out;
    size_t p;
    Var *var_list;
    size_t label_count;
};

unsigned long CalcHash_djb(const char *word);   // NOTE Все функции
void BackEnding(Forest *tree, Node *node);

void CreateAsm(Forest *tree, BackEnd *context, Node *node);

void CreateOP(Forest *tree, BackEnd *context, Node *node);
void CreateNUM(Forest *tree, BackEnd *context, Node *node);
void CreateVAR(Forest *tree, BackEnd *context, Node *node);
void CreateEQUAL(Forest *tree, BackEnd *context, Node *node);
void CreateIF(Forest *tree, BackEnd *context, Node *node);
void CreateGET(Forest *tree, BackEnd *context, Node *node);
void CreateSQRT(Forest *tree, BackEnd *context, Node *node);
void CreateADD(Forest *tree, BackEnd *context, Node *node);
void CreateSUB(Forest *tree, BackEnd *context, Node *node);
void CreateMUL(Forest *tree, BackEnd *context, Node *node);
void CreateDIV(Forest *tree, BackEnd *context, Node *node);
void CreateEND(Forest *tree, BackEnd *context, Node *node);

const char *TuneVar(Forest *tree, BackEnd *context, Node *node);
const char *Reg(const size_t index);

void BackEnding(Forest *tree, Node *node)
{
    GONDON(tree)
    BackEnd context = {};
    context.var_list = (Var *) calloc(NUMBER_REGISTERS, sizeof(Var));

    context.file_out = fopen(FILE_OUT_NAME, "w");
    GONDON(context.file_out)

    CreateAsm(tree, &context, node);
    fclose(context.file_out);
}

void CreateAsm(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return;

    switch (node->type) {
        case OP: CreateOP(tree, context, node);       return;
        case NUM: CreateNUM(tree, context, node);     return;
        case VAR: CreateVAR(tree, context, node);     return;
        case EQUAL: CreateEQUAL(tree, context, node); return;
        case IF:   CreateIF(tree, context, node);     return;
        case GET:  CreateGET(tree, context, node);    return;
        case SQR:  CreateSQRT(tree, context, node);    return;
        case OP_ADD: CreateADD(tree, context, node);  return;
        case OP_SUB: CreateSUB(tree, context, node);  return;
        case OP_MUL: CreateMUL(tree, context, node);  return;
        case OP_DIV: CreateDIV(tree, context, node);  return;
        case END: CreateEND(tree, context, node);     return;
        default: GONDON(false)
    }
}

void CreateOP(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    // fprintf(context->file_out, "\n");
    CreateAsm(tree, context, node->right);
}

void CreateNUM(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    fprintf(context->file_out, "push %lg\n", node->value.number);
}

void CreateVAR(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    unsigned long hash = CalcHash_djb(node->value.name);
    for (size_t i = 0; i < context->p; i++) {
        if (context->var_list[i].hash == hash) {
            fprintf(context->file_out, "pushr %s\n", context->var_list[i].reg);
            return;
        }
    }
    GONDON(false)
}

void CreateEQUAL(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "popr %s\n", TuneVar(tree, context, node->left));
}

void CreateIF(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    size_t label_now = context->label_count++;
    CreateAsm(tree, context, node->left);
    fprintf(context->file_out, "push 0\n");
    fprintf(context->file_out, "je :IF%zu\n", label_now);
    fprintf(context->file_out, "\n");
    CreateAsm(tree, context, node->right->left);
    fprintf(context->file_out, "jmp :ENDIF%zu\n", label_now);
    fprintf(context->file_out, "\n");
    fprintf(context->file_out, ":IF%zu\n", label_now);
    CreateAsm(tree, context, node->right->right);
    fprintf(context->file_out, ":ENDIF%zu\n", label_now);
    // fprintf(context->file_out, ":ENDIF0%zu\n", label_now);
}

void CreateGET(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    fprintf(context->file_out, "in %s\n", TuneVar(tree, context, node->left));
    // fprintf(context->file_out, );
}

void CreateSQRT(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    fprintf(context->file_out, "sqrt\n");
    return;
}

void CreateADD(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "add\n");
}
void CreateSUB(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "sub\n");
}
void CreateMUL(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "mul\n");
}
void CreateDIV(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "div\n");
}

void CreateEND(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    fprintf(context->file_out, "hlt\n");
    return;
}

const char *TuneVar(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    if (node->type != VAR) {
        GONDON(false)
    }
    unsigned long hash = CalcHash_djb(node->value.name);
    for (size_t i = 0; i < context->p; i++) {
        if (context->var_list[i].hash == hash) {
            return context->var_list[i].reg;
        }
    }
    context->var_list[context->p].name = node->value.name;
    context->var_list[context->p].hash = hash;
    context->var_list[context->p].reg = Reg(context->p);
    return context->var_list[context->p++].reg;
}

const char *Reg(const size_t index)
{
    switch (index) {
        case AX: return "ax";
        case BX: return "bx";
        case CX: return "cx";
        case DX: return "dx";
        default: GONDON(false)
    }
}

unsigned long CalcHash_djb(const char *word)
{
    GONDON(word)
    unsigned long hash = 5381;

    while (*word != '\0') {
        hash = ((hash << 5) + hash) + *(word++);
    }
    return hash;
}