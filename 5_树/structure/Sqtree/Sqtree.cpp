/*
二叉树的顺序存储（只适合存储完全二叉树）
左孩子：2i
右孩子：2i+1
父节点：[i/2]
高度：[log2(n+1)]
*/
#include <iostream>
using namespace std;

#define MaxSize 100 // 根据需要调整数组大小
typedef struct TreeNode
{
    int data;
    bool isEmpty;
} TreeNode;

TreeNode Sqtree[MaxSize]; // 顺序存储二叉树，数组大小根据需要调整

int toleft(int i)
{
    return i * 2;
}
int toright(int i)
{
    return i * 2 + 1;
}
int toparent(int i)
{
    return i / 2;
}
