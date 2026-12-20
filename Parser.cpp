#include "Library.h"
#include "Flexer.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "DSL.h"

void RecursiveSpusk(Forest *tree, Flex *data);
void CountTree(Forest *tree, Node *node);

Node *GetG(Forest *tree, Flex *data);
Node *GetOP(Forest *tree, Flex *data);
Node *GetIF(Forest *tree, Flex *data);
Node *GetGET(Forest *tree, Flex *data);
Node *GetASS(Forest *tree, Flex *data); // Выражение вида Петя = 1,
Node *GetBLOCK(Forest *tree, Flex *data);
Node *GetE(Forest *tree, Flex *data);
Node *GetT(Forest *tree, Flex *data);
Node *GetQ(Forest *tree, Flex *data);
Node *GetSQRT(Forest *tree, Flex *data);
Node *GetP(Forest *tree, Flex *data);

// void  FlexInit(Flex *data, const char *buffer);
// bool CheckP(Forest *tree, Flex *data, const char *func, int offset, int *func_type);
// int   CheckFunc(Forest *tree, Flex *data, const char *func);
// Unar *CreateOperations();

void RecursiveSpusk(Forest *tree, Flex *data)
{
    GONDON(tree)

    tree->root = GetG(tree, data);
    CountTree(tree, tree->root);
    printf("%zu\n", tree->size);
}

Node *GetG(Forest *tree, Flex *data)
{
    data->lex_p = 0;
    Node *val = GetOP(tree, data);
    GONDON(_ISLEXEND)
    if (val == NULL)
        val = _END(NULL, NULL);
    else {
        Node *paste = val;
        while (paste->right != NULL)
            paste = paste->right;
        paste->right = _END(NULL, NULL);
    }
    // printf("%p\n", val);
    return val;
}

Node *GetOP(Forest *tree, Flex *data)
{
    Node *head = NULL;
    Node *tail = NULL;

    while (_ISLEXIF || _ISLEXVAR || _ISLEXGET) {
        Node *val = NULL;
        switch (data->lex_list[data->lex_p]->type) {
            case IF: val = GetIF(tree, data); break;
            case VAR: val = GetASS(tree, data); break;
            case GET: val = GetGET(tree, data); break;
            default: GONDON(false)
        }
        Node *val2 = _OP(val, NULL);
        if (head == NULL) {
            head = val2;
            tail = val2;
        }
        else {
            tail->right = val2;
            tail = val2;
        }
    }
    return head;
}

Node *GetBLOCK(Forest *tree, Flex *data)
{
    Node *val = NULL;
    if (_ISLEXLBODY) {
        data->lex_p++;
        val = GetOP(tree, data);
        GONDON(_ISLEXRBODY)
        data->lex_p++;
        return val;
    }
    GONDON(false)
}

Node *GetIF(Forest *tree, Flex *data)
{
    Node *cond = NULL;
    Node *body = NULL;
    if(_ISLEXIF) {
        data->lex_p++;
        GONDON(_ISLEXLBRACK)
        data->lex_p++;
        cond = GetE(tree, data);
        GONDON(_ISLEXRBRACK)
        data->lex_p++;
        body = GetBLOCK(tree, data);
    }
    else
        return NULL;
    if (!_ISLEXELSE)
        return _IF(cond, _ELSE(body, NULL));
    data->lex_p++;
    if (_ISLEXIF)
        return _IF(cond, _ELSE(body, GetIF(tree, data)));
    return _IF(cond, _ELSE(body, GetBLOCK(tree, data)));

}

Node *GetGET(Forest *tree, Flex *data)
{
    GONDON(tree)
    Node *val = NULL;
    if (_ISLEXGET) {
        data->lex_p++;
        if (_ISLEXVAR) {
            val = _GET(_VAR(data->lex_list[data->lex_p]->value.name), NULL);
            data->lex_p++;
        }
        GONDON(_ISLEXOP)
        data->lex_p++;
        return val;
    }
    GONDON(false)
}

Node *GetASS(Forest *tree, Flex *data)
{
    Node *val = NULL;
    if (_ISLEXVAR) {
        val = _VAR(data->lex_list[data->lex_p]->value.name);
        data->lex_p++;
        GONDON(_ISLEXEQUAL)
        data->lex_p++;
        Node *val2 = GetE(tree, data);
        GONDON(_ISLEXOP)
        data->lex_p++;
        return _EQUAL(val, val2);
    }
    return NULL;
}

Node *GetE(Forest *tree, Flex *data)
{
    Node *val = GetT(tree, data);
    while(_ISLEXADD || _ISLEXSUB) {
        int op = data->lex_list[data->lex_p]->type;
        data->lex_p++;

        Node *val2 = GetT(tree, data);
        val = (op == OP_ADD) ? _ADD(val, val2) : _SUB(val, val2);
    }
    return val;
}

Node *GetT(Forest *tree, Flex *data)
{
    Node *val = GetQ(tree, data);
    while(_ISLEXMUL || _ISLEXDIV) {
        int op = data->lex_list[data->lex_p]->type;
        data->lex_p++;
        Node *val2 = GetQ(tree, data);
        val = (op == OP_MUL) ? _MUL(val, val2) : _DIV(val, val2);
    }
    return val;
}

Node *GetQ(Forest *tree, Flex *data)
{
    GONDON(tree)
    Node *val = NULL;
    if (_ISLEXSQR) {
        val = GetSQRT(tree, data);
        return val;
    }
    val = GetP(tree, data);
    return val;
}

Node *GetSQRT(Forest *tree, Flex *data)
{
    GONDON(tree)
    Node *val = NULL;
    if (_ISLEXSQR) {
        data->lex_p++;
        GONDON(_ISLEXLBRACK)
        data->lex_p++;
        val = _SQR(GetE(tree, data), NULL);
        GONDON(_ISLEXRBRACK)
        data->lex_p++;
        return val;
    }
    GONDON(false)
}

Node *GetP(Forest *tree, Flex *data)
{
    Node *val = NULL;
    if (_ISLEXLBRACK) {
        data->lex_p++;
        val = GetE(tree, data);
        GONDON(_ISLEXRBRACK)
        data->lex_p++;
        return val;
    }
    if (_ISLEXVAR)
        return _VAR(data->lex_list[data->lex_p++]->value.name);
    if (_ISLEXNUM)
        return _NUM(data->lex_list[data->lex_p++]->value.number);

    return val;
}

void CountTree(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return;
    tree->size++;
    CountTree(tree, node->left);
    CountTree(tree, node->right);
}

// Node *GetV(Forest *tree, Flex *data)
// {
    // Node *val = NULL;
    // char *var = (char *) calloc(literal_size, sizeof(char));
    // GONDON(var)
    // int offset = 0;
// 
    // if ('A' <= data->buffer[data->lex_p] && data->buffer[data->lex_p] <= 'Z'
        // || 'a' <= data->buffer[data->lex_p] && data->buffer[data->lex_p] <= 'z' || data->buffer[data->lex_p] == '_') {
        // sscanf(&data->buffer[data->lex_p], "%[A-Za-z0-9_]%n", var, &offset);
        // val = _VAR(var);
        // data->lex_p += (size_t) offset;
    // }
    // else
        // SyntaxError(data);
// 
    // return val;
// }
// 
// Node *GetN(Forest *tree, Flex *data)
// {
    // double val = 0;
    // int offset = 0;
    // if (sscanf(&data->buffer[data->lex_p], "%lg%n", &val, &offset) > 0)
        // data->lex_p += (size_t) offset;
    // else
        // SyntaxError(data);
// 
    // return _NUM(val);
    // while ('0' <= data->buffer[data->lex_p] && data->buffer[data->lex_p] <= '9') {
        // val = val * 10 + data->buffer[data->lex_p] - '0';
        // data->lex_p++;
    // }
    // return _NUM(val);
// }


// Node *GetS(Forest *tree, Flex *data)
// {
    // Node *val = GetF(tree, data);
    // while (data->buffer[data->lex_p] == '^') {
        // int op = data->lex_p;
        // data->lex_p++;
        // Node *val2 = GetF(tree, data);
        // val = _POW(val, val2);
    // }
    // return val;
// }

// Node *GetF(Forest *tree, Flex *data)
// {
    // Node *val = NULL;
    // char *func = (char *) calloc(literal_size, sizeof(char));
    // GONDON(func)
// 
    // int offset = 0;
    // sscanf(&data->buffer[data->lex_p], "%[A-Za-z0-9_]%n", func, &offset);
    // int func_type = 0;
    // if (CheckP(tree, data, func, offset, &func_type))
        // return GetP(tree, data);
    // 
    // data->lex_p += offset;
    // if (data->buffer[data->lex_p] == '(') {
        // data->lex_p++;
        // val = GetE(tree, data);
        // if (data->buffer[data->lex_p] != ')')
            // SyntaxError(data);
        // data->lex_p++;
    // }
    // else {
        // SyntaxError(data);
    // }
    // return NewNode(tree, OP, (NValue) {.op = (OpType) func_type}, NULL, val);
// }

// bool CheckP(Forest *tree, Flex *data, const char *func, int offset, int *func_type)
// {
    // if (offset != 2 && offset != 3 || isdigit(func[0]) || func[0] == '-') {    // Optimization
        // return true;
    // }
    // *func_type = CheckFunc(tree, data, func);   // Check
    // if (*func_type < 0) {
        // return true;
    // }
    // return false;
// }
// 
// int CheckFunc(Forest *tree, Flex *data, const char *func)
// {
    // GONDON(tree)
    // for (int i = 0; i < number_of_unar; i++) {
        // printf("name: %s, func: %s\n", data->un_oper[i].name, func);
        // if (strcmp(data->un_oper[i].name, func) != 0)
            // continue;
        // return data->un_oper[i].type;
    // }
    // return NON_FINDED;
// }