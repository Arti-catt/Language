#include "Library.h"
#include "Tree.h"

const char *FILE_IN_NAME = "in.txt";

enum States {
    SPACE,
    COMM,
};

struct Flex {
    size_t p;
    char *buffer;
    size_t buff_size;

    Node *lex_list;
};

FILE *file_in = NULL;
const size_t LEX_LIMIT = 100;   // Ограничение на количество лексем

void FlexInit(Flex *data);
void ReadFile(const char *file_name, Flex *data);
size_t FileSize(const char *file_name);

int CheckState(Flex *data);

Node *Flexer()
{
    Flex data = {};
    ReadFile(FILE_IN_NAME, &data);
    Node *lex_list = (Node *) calloc(LEX_LIMIT, sizeof(Node));

    while (data.p < data.buff_size) {
        int type = CheckState(&data);
        switch (data.buffer[data.p]) {
            case ' ': case '\t': case '\n': data.p++; break;
            
        }
    }
    return data.lex_list;
}

int CheckState(Flex *data)
{
    GONDON(data)

    return 0;
}

void ReadFile(const char *file_name, Flex *data)
{
    int file_in = open(FILE_IN_NAME, O_RDONLY, 0);
    GONDON(file_in > 0)
    data->buff_size = FileSize(file_name);

    data->buffer = (char *) calloc(data->buff_size + 1, sizeof(char));
    int check = read(file_in, data->buffer, data->buff_size);
    GONDON(check > 0)

    data->buffer[data->buff_size] = '\0';
    (data->buff_size)++;
    close(file_in);
}

size_t FileSize(const char *file_name)
{
    GONDON(file_name)

    struct stat file_info = {};
    stat(file_name, &file_info);
    return file_info.st_size;
}