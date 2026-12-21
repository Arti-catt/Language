#include "Library.h"
#include "Tree.h"
#include "DSL.h"

const char *FILE_IN_NAME = "Quadro.txt";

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

const size_t LEX_LIMIT = 1000;   // Ограничение на количество лексем
const size_t literal_size = 100; // Длина лексемы, предел

// NOTE тут все функции

void Flexer(Flex *data);
void ReadFile(const char *file_name, Flex *data);
size_t FileSize(const char *file_name);
void CreateKeyWords(Flex *data);
void SyntaxError(Flex *data);

void Number(Flex *data);
void Equal(Flex *data);
void Frac(Flex *data);
void Add(Flex *data);
void Minus(Flex *data);
void Mul(Flex *data);
void Greater(Flex *data);
void Lower(Flex *data);
void LeftBr(Flex *data);
void RightBr(Flex *data);
void Op(Flex *data);
void Lbody(Flex *data);
void Rbody(Flex *data);
void End(Flex *data);
void CheckKeyWord(Flex *data);
int  CheckKey(Flex *data, const char *word);
void AddKey(Flex *data, int type);

void CreateKeyWords(Flex *data)
{
    static Key list[] = {
        {"ежели", IF},
        {"иначе", ELSE},
        {"возьми", GET},
        {"корешок", SQR},
        {"выкинь", OUTPUT},
        {"крутим", WHILE},
    };
    data->key_list = list;
    data->key_list_size = sizeof(list) / sizeof(list[0]);
}
// NOTE Flexer
void Flexer(Flex *data)
{
    ReadFile(FILE_IN_NAME, data);
    data->lex_list = (Node **) calloc(LEX_LIMIT, sizeof(Node *));
    CreateKeyWords(data);

    while (*data->p != '\0') {
        // int type = CheckState(data);
        switch (*data->p) {
            case ' ': case '\t': case '\n': data->p++; break;
            case '0': case '1': case '2': case '3':
            case '4': case '5': case '6':
            case '7': case '8':
            case '9': Number(data);       break;
            case '=': Equal(data);        break;
            case '/': Frac(data);         break;
            case '+': Add(data);          break;
            case '-': Minus(data);        break;
            case '*': Mul(data);          break;
            case '>': Greater(data);      break;
            case '<': Lower(data);        break;
            case '(': LeftBr(data);       break;
            case ')': RightBr(data);      break;
            case ',': Op(data);           break;
            case '{': Lbody(data);        break;
            case '}': Rbody(data);        break;
            default:  CheckKeyWord(data); break;
        }
    }
    if (*data->p == '\0')
        End(data);

    data->lex_list_size = data->lex_p;
    data->lex_p = 0;
}

void Number(Flex *data)
{
    GONDON(data)

    double val = 0;
    int offset = 0;
    if (sscanf(data->p, "%lg%n", &val, &offset) > 0)
        data->p += (size_t) offset;
    else
        SyntaxError(data);
    data->lex_list[data->lex_p++] = _NUM(val);
}

void Equal(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _EQUAL(NULL, NULL);
    data->p++;
}

void Frac(Flex *data)
{
    GONDON(data)

    if (!_STATE(1, '/')) {
        data->lex_list[data->lex_p++] = _DIV(NULL, NULL);
        data->p++;
        return;
    }
    int end = data->buffer[data->buff_size - 1];
    while (*data->p != end &&  *(data->p++) != '\n') {}
}

void Add(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _ADD(NULL, NULL);
    data->p++;
}

void Minus(Flex *data)
{
    GONDON(data)
    else {
        data->lex_list[data->lex_p++] = _SUB(NULL, NULL);
        data->p++;
    }
}

void Mul(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _MUL(NULL, NULL);
    data->p++;
}

void Greater(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _GREATER(NULL, NULL);
    data->p++;
}

void Lower(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _LOWER(NULL, NULL);
    data->p++;
}

void LeftBr(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _LBRACK(NULL, NULL);
    data->p++;
}

void RightBr(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _RBRACK(NULL, NULL);
    data->p++;
}

void Op(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _OP(NULL, NULL);
    data->p++;
}

void Lbody(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _LBODY(NULL, NULL);
    data->p++;
}

void Rbody(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _RBODY(NULL, NULL);
    data->p++;
}

void End(Flex *data)
{
    GONDON(data)
    data->lex_list[data->lex_p++] = _END(NULL, NULL);
}

void CheckKeyWord(Flex *data)
{
    GONDON(data)

    char *word = (char *) calloc(literal_size, sizeof(char));
    GONDON(word)

    int offset = 0;
    int check = sscanf(data->p, "%[^ \t\n(){}<>,;=+*/-]%n", word, &offset);
    if (check == 0)
        SyntaxError(data);

    int type = CheckKey(data, word);   // Check
    if (type < 0) {
        data->lex_list[data->lex_p++] = _VAR(word);
        data->p += offset;
        return;
    }
    AddKey(data, type);
    data->p += offset;
}

int CheckKey(Flex *data, const char *word)
{
    GONDON(data)
    for (size_t i = 0; i < data->key_list_size; i++) {
        // printf("name: %s, func: %s\n", data->un_oper[i].name, func);
        if (strcmp(data->key_list[i].word, word) != 0)
            continue;
        return data->key_list[i].type;
    }
    return NON_FINDED;
}
// NOTE Key words
void AddKey(Flex *data, int type) // TODO: delete names of the nodes, only type
{
    GONDON(data)
    switch (type) {
        case IF: data->lex_list[data->lex_p++] = _IF(NULL, NULL); break;
        case ELSE: data->lex_list[data->lex_p++] = _ELSE(NULL, NULL); break;
        case GET: data->lex_list[data->lex_p++] = _GET(NULL, NULL); break;
        case SQR: data->lex_list[data->lex_p++] = _SQR(NULL, NULL); break;
        case OUTPUT: data->lex_list[data->lex_p++] = _OUTPUT(NULL, NULL); break;
        case WHILE: data->lex_list[data->lex_p++] = _WHILE(NULL, NULL); break;
        default: GONDON(false)
    }
}    


void ReadFile(const char *file_name, Flex *data)
{
    int file_in = open(FILE_IN_NAME, O_RDONLY, 0);
    GONDON(file_in >= 0)
    data->buff_size = FileSize(file_name);

    data->buffer = (char *) calloc(data->buff_size + 1, sizeof(char));
    int check = read(file_in, data->buffer, data->buff_size);
    GONDON(check >= 0)

    data->buffer[data->buff_size] = '\0';
    data->p = data->buffer;
    data->buff_size++;
    close(file_in);
}

size_t FileSize(const char *file_name)
{
    GONDON(file_name)

    struct stat file_info = {};
    stat(file_name, &file_info);
    return file_info.st_size;
}

void SyntaxError(Flex *data)
{
    GONDON(data)

    fprintf(stderr, "Syntax %sERROR%s in file \"%s\":\n", RED, RES, FILE_IN_NAME);
    char *pointer = data->buffer;
    while (pointer != data->p) {
        if (*pointer != '\n') {
            ++pointer;
            continue;
        }
        data->buffer = ++pointer;
    }
    for (pointer = data->buffer; pointer != data->p; pointer++)
        fprintf(stderr, " ");
    fprintf(stderr, "|\n");

    for (pointer = data->buffer; pointer != data->p; pointer++)
        fprintf(stderr, " ");
    fprintf(stderr, "V\n");

    fprintf(stderr, "%s\n", data->buffer);
    exit(true);
}