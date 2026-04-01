// 二叉树的链式存储（适合存储任意二叉树）
#include <iostream>
using namespace std;

typedef struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
} Node;
