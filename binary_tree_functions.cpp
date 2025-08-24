#include "binary_tree_functions.h"

int Rand()
{
    random_device rd;
    mt19937 R(rd());
    int r = R();
    if(r<0)
    {
        r = -r;
    }
    return r;
}

//вставка
Node* Insert(Node *root, int key)
{
    if(root == nullptr)
    {
        root = new Node;
        root->key = key;
        return root;
    }

    if (key < root->key)
    {
        if(root->left)
        {
            return Insert(root->left, key);
        }
        else
        {
            root->left = new Node;
            root->left->key = key;
            return root->left;
        }
    }
    else if(key > root->key)
    {
        if(root->right)
        {
            return Insert(root->right, key);
        }
        else
        {
            root->right = new Node;
            root->right->key = key;
            return root->right;
        }
    }
    else // root->key == key
    {
        return nullptr;
    }
}

//создание рандомно
Node* CreateBinaryTree(int nodes_number)
{
    if(nodes_number <= 0)
    {
        return nullptr;
    }

    Node *root = new Node;
    int k = -99 + Rand()%199;
    root->key = k;

    for(int i = 1; i < nodes_number; ++i)
    {
        k = -99 + Rand()%199;
        Insert(root, k);
    }

    return root;
}

//вывод дерева в файл
void PutTreeInFile(Node *root, ofstream& file, int indent, ArrowType came)
{
    stringstream ss;
    if (root)
    {
        int indent_param = indent + 4 + static_cast<int>(to_string(root->key).size());

        PutTreeInFile(root->right, file, indent_param, ArrowType::left);
        if(came == ArrowType::left)
        {
            ss << setw(indent+3) << ".-->" << root->key << '\n';
            file << ss.str();
        }
        else if(came == ArrowType::right)
        {
            ss << setw(indent+3) << "`-->" << root->key << '\n';
            file << ss.str();
        }
        else
        {
            ss << setw(indent+3) << "--->" << root->key << '\n';
            file << ss.str();
        }
        PutTreeInFile(root->left, file, indent_param, ArrowType::right);
    }
}
