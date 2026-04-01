// 二叉树的链式存储（适合存储任意二叉树）
#include <iostream>
using namespace std;

typedef struct TreeNode
{
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
    struct TreeNode *parent; // 可选，指向父节点的指针
} TreeNode, *Tree;

TreeNode *CreateNode(int data)
{
    TreeNode *p = new TreeNode;
    p->data = data;
    p->left = NULL;
    p->right = NULL;
    p->parent = NULL;
    return p;
}

bool InsertLeft(TreeNode *parent, int data)
{
    if (parent == NULL)
        return false;
    if (parent->left != NULL)
        return false; // 已经有左孩子了
    TreeNode *child = CreateNode(data);
    parent->left = child;
    child->parent = parent; // 设置父节点指针
    return true;
}

bool InsertRight(TreeNode *parent, int data)
{
    if (parent == NULL)
        return false;
    if (parent->right != NULL)
        return false; // 已经有右孩子了
    TreeNode *child = CreateNode(data);
    parent->right = child;
    child->parent = parent; // 设置父节点指针
    return true;
}

void PreOrder(TreeNode *Node)
{
    if (Node == NULL)
        return;
    cout << Node->data << " ";
    PreOrder(Node->left);
    PreOrder(Node->right);
}

void InOrder(TreeNode *Node)
{
    if (Node == NULL)
        return;
    InOrder(Node->left);
    cout << Node->data << " ";
    InOrder(Node->right);
}

void PostOrder(TreeNode *Node)
{
    if (Node == NULL)
        return;
    PostOrder(Node->left);
    PostOrder(Node->right);
    cout << Node->data << " ";
}

int Treedepth(TreeNode *Node)
{
    if (Node == NULL)
        return 0;
    int l = Treedepth(Node->left);
    int r = Treedepth(Node->right);
    return max(l, r) + 1;
}

int main()
{
    TreeNode *root = CreateNode(1); // 创建根节点
    InsertLeft(root, 2);            // 插入左孩子
    InsertRight(root, 3);           // 插入右孩子
    InsertLeft(root->left, 4);      // 插入左孩子的左孩子
    InsertRight(root->left, 5);     // 插入左孩子的右孩子
                                    /*
                                    结构：
                                            1
                                        2       3
                                      4   5
                                    */
    cout << "PreOrder: ";
    PreOrder(root);
    cout << endl;

    cout << "InOrder: ";
    InOrder(root);
    cout << endl;

    cout << "PostOrder: ";
    PostOrder(root);
    cout << endl;

    cout << "Tree depth: " << Treedepth(root) << endl;

    return 0;
}