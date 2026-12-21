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