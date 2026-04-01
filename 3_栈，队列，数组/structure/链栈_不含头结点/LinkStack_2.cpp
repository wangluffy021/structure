// 链栈(不带头结点)
#include <iostream>
#include <cstdlib>
using namespace std;

typedef struct StackNode
{
    int data;
    struct StackNode *next;
} StackNode, *LinkStack;

bool InitStack(LinkStack &S);
bool Push(LinkStack &S, int e);
bool Pop(LinkStack &S, int &e);
bool GetTop(LinkStack S, int &e);

int main()
{

    return 0;
}

bool InitStack(LinkStack &S){
    S = NULL;
    return true;
}

    bool Push(LinkStack &S, int e)
{
    StackNode *p = (StackNode *)malloc(sizeof(StackNode));
    if (p == NULL)
    {
        return false;
    }
    p->data = e;
    p->next = S;
    S = p;
    return true;
}

bool Pop(LinkStack &S, int &e)
{
    if (S == NULL)
    {
        return false;
    }
    e = S->data;
    StackNode *q = S;
    S = S->next;
    free(q);
    return true;
}

bool GetTop(LinkStack S, int &e)
{
    if (S == NULL)
    {
        return false;
    }
    e = S->data;
    return true;
}
