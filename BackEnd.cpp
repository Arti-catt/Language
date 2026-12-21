#include "Library.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "VM_Libs_Enums.h"
#include "DSL.h"


const char *FILE_IN_NAME = "Tree.txt";
const char *FILE_OUT_NAME = "in.asm";
const int token_size = 100;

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

struct Reader {
    char *buffer;
    char *p;
};

struct Names {
    int type;
    unsigned long hash;
};

void ReadTree(Forest *tree);
Node *RecRead(Forest *tree, Reader *data);
int TakeType(const char *word);
void SkipSpaces(Reader *data);
Names *CreateNames(size_t *size);
char *ReadFile(const char *file_name);
size_t FileSize(const char *file_name);

unsigned long CalcHash_djb(const char *word);   // NOTE Все функции
void BackEnding(Forest *tree, Node *node);

void CreateAsm(Forest *tree, BackEnd *context, Node *node);

void CreateOP(Forest *tree, BackEnd *context, Node *node);
void CreateNUM(Forest *tree, BackEnd *context, Node *node);
void CreateVAR(Forest *tree, BackEnd *context, Node *node);
void CreateEQUAL(Forest *tree, BackEnd *context, Node *node);
void CreateIF(Forest *tree, BackEnd *context, Node *node);
void CreateWHILE(Forest *tree, BackEnd *context, Node *node);
void CreateGET(Forest *tree, BackEnd *context, Node *node);
void CreateSQRT(Forest *tree, BackEnd *context, Node *node);
void CreateOUT(Forest *tree, BackEnd *context, Node *node);
void CreateADD(Forest *tree, BackEnd *context, Node *node);
void CreateSUB(Forest *tree, BackEnd *context, Node *node);
void CreateMUL(Forest *tree, BackEnd *context, Node *node);
void CreateDIV(Forest *tree, BackEnd *context, Node *node);
void CreateGREATER(Forest *tree, BackEnd *context, Node *node);
void CreateLOWER(Forest *tree, BackEnd *context, Node *node);
void CreateEND(Forest *tree, BackEnd *context, Node *node);

const char *TuneVar(Forest *tree, BackEnd *context, Node *node);
const char *Reg(const size_t index);

int main()
{
    Forest tree = {};
    TreeInit(&tree);
    ReadTree(&tree);
    BackEnding(&tree, tree.root);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    return 0;
}

void ReadTree(Forest *tree)
{
    GONDON(tree)
    Reader data = {};
    data.buffer = ReadFile(FILE_IN_NAME);
    data.p = data.buffer;
    tree->root = RecRead(tree, &data);
}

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
        case OP:      CreateOP(tree, context, node);      return;
        case NUM:     CreateNUM(tree, context, node);     return;
        case VAR:     CreateVAR(tree, context, node);     return;
        case EQUAL:   CreateEQUAL(tree, context, node);   return;
        case IF:      CreateIF(tree, context, node);      return;
        case WHILE:   CreateWHILE(tree, context, node);   return;
        case GET:     CreateGET(tree, context, node);     return;
        case SQR:     CreateSQRT(tree, context, node);    return;
        case OUTPUT:  CreateOUT(tree, context, node);     return;
        case OP_ADD:  CreateADD(tree, context, node);     return;
        case OP_SUB:  CreateSUB(tree, context, node);     return;
        case OP_MUL:  CreateMUL(tree, context, node);     return;
        case OP_DIV:  CreateDIV(tree, context, node);     return;
        case GREATER: CreateGREATER(tree, context, node); return;
        case LOWER:   CreateLOWER(tree, context, node);   return;
        case END:     CreateEND(tree, context, node);     return;
        default:      GONDON(false)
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
    size_t label_now = context->label_count;
    CreateAsm(tree, context, node->left);
    if (!(node->left->type == GREATER) && !(node->left->type == LOWER)) {
        fprintf(context->file_out, "push 0\n");
        fprintf(context->file_out, "je :SKIP%zu\n", label_now);
    }
    context->label_count++;
    fprintf(context->file_out, "\n");
    CreateAsm(tree, context, node->right->left);
    fprintf(context->file_out, "jmp :ENDIF%zu\n", label_now);
    fprintf(context->file_out, "\n");
    fprintf(context->file_out, ":SKIP%zu\n", label_now);
    CreateAsm(tree, context, node->right->right);
    fprintf(context->file_out, ":ENDIF%zu\n", label_now);
    // fprintf(context->file_out, ":ENDIF0%zu\n", label_now);
}

void CreateWHILE(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree);
    GONDON(context);
    GONDON(node);

    size_t label_now = context->label_count;

    fprintf(context->file_out, ":WHILE%zu\n", label_now);
    CreateAsm(tree, context, node->left);

    if (!(node->left->type == GREATER) && !(node->left->type == LOWER)) {
        fprintf(context->file_out, "push 0\n");
        fprintf(context->file_out, "je :SKIP%zu\n", label_now);
    }
    fprintf(context->file_out, "\n");

    context->label_count++;
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "jmp :WHILE%zu\n", label_now);
    fprintf(context->file_out, ":SKIP%zu\n\n", label_now);
}

void CreateGET(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    fprintf(context->file_out, "in\npopr %s\n", TuneVar(tree, context, node->left));
    // fprintf(context->file_out, );
}

void CreateSQRT(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    fprintf(context->file_out, "sqrt\n");
    return;
}

void CreateOUT(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    fprintf(context->file_out, "out\n");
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

void CreateGREATER(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "jbe :SKIP%zu\n", context->label_count);
    return;
}

void CreateLOWER(Forest *tree, BackEnd *context, Node *node)
{
    GONDON(tree)
    CreateAsm(tree, context, node->left);
    CreateAsm(tree, context, node->right);
    fprintf(context->file_out, "jae :SKIP%zu\n", context->label_count);
    return;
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
        case EX: return "ex";
        case FX: return "fx";
        case GX: return "gx";
        case HX: return "hx";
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

char *ReadFile(const char *file_name)
{
    int file_in = open(FILE_IN_NAME, O_RDONLY, 0);
    GONDON(file_in >= 0)
    size_t size = FileSize(file_name);

    char *buffer = (char *) calloc(size + 1, sizeof(char));
    int check = read(file_in, buffer, size);
    GONDON(check >= 0)

    buffer[size] = '\0';
    close(file_in);
    return buffer;
}

size_t FileSize(const char *file_name)
{
    GONDON(file_name)

    struct stat file_info = {};
    stat(file_name, &file_info);
    return file_info.st_size;
}

Node *RecRead(Forest *tree, Reader *data)
{
    GONDON(tree)
    SkipSpaces(data);
    if (strncmp(data->p, "nil", 3) == 0 && isspace(data->p[3])) {
        data->p += 3;
        return NULL;
    }
    GONDON(*data->p == '(')
    data->p++;
    SkipSpaces(data);

    int offset = 0;
    char word[token_size] = {};
    sscanf(data->p, "%[^ \t\n()]%n", word, &offset);
    data->p += offset;

    Node *left = RecRead(tree, data);
    Node *right = RecRead(tree, data);
    SkipSpaces(data);
    GONDON(*data->p == ')')
    data->p++;

    int type = TakeType(word);
    if (type == NUM) {
        double val = 0;
        sscanf(word, "%lg", &val);
        return _NUM(val);
    }
    if (type == VAR) {
        return _VAR(strdup(word));
    }
    return NewNode((NType) type, (NValue) {.name = strdup(word)}, left, right);
}

void SkipSpaces(Reader *data)
{
    GONDON(data)
    while (*data->p == ' ' || *data->p == '\t' || *data->p == '\n')
        data->p++;
    return;
}

int TakeType(const char *word)
{
    GONDON(word)
    if (isdigit(word[0]))
        return NUM;
    static size_t size = 0;
    static Names *list = CreateNames(&size);

    unsigned long hash = CalcHash_djb(word);
    for (size_t i = 0; i < size; i++) {
        if (list[i].hash == hash)
            return list[i].type;
    }
    return VAR;
}

Names *CreateNames(size_t *size)
{
    static Names list[] = {
        {OP, CalcHash_djb("OP")},
        {IF, CalcHash_djb("IF")},
        {ELSE, CalcHash_djb("ELSE")},
        {WHILE, CalcHash_djb("WHILE")},
        {EQUAL, CalcHash_djb("EQUAL")},
        {OP_ADD, CalcHash_djb("ADD")},
        {OP_SUB, CalcHash_djb("SUB")},
        {OP_MUL, CalcHash_djb("MUL")},
        {OP_DIV, CalcHash_djb("DIV")},
        {GREATER, CalcHash_djb("GREATER")},
        {LOWER, CalcHash_djb("LOWER")},
        {END, CalcHash_djb("END")},
        {GET, CalcHash_djb("GET")},
        {SQR, CalcHash_djb("SQRT")},
        {OUTPUT, CalcHash_djb("OUT")},
    };
    *size = sizeof(list) / sizeof(list[0]);
    return list;
}