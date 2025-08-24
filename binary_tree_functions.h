#ifndef KP_BINARY_TREE_FUNCTIONS_H
#define KP_BINARY_TREE_FUNCTIONS_H

#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <fstream>

using namespace std;

enum class ArrowType
{
    left,
    right,
    root,
};

struct Node
{
    int key = 0;
    Node *left = nullptr;
    Node *right = nullptr;
};

int Rand();

//вставка
Node* Insert(Node *root, int key);

//создание рандомно
Node* CreateBinaryTree(int nodes_number);

//вывод дерева в файл
void PutTreeInFile(Node *root, ofstream& file, int indent = 0, ArrowType came = ArrowType::root);
#endif //KP_BINARY_TREE_FUNCTIONS_H
