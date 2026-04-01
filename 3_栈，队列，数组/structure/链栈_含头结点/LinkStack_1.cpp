// 链栈(带头结点)
#include <iostream>
#include <stdlib.h>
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

bool InitStack(LinkStack &S)
{
    S = (StackNode *)malloc(sizeof(StackNode));
    if (S == NULL)
    {
        return false;
    }
    S->next = NULL;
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
    p->next = S->next;
    S->next = p;
    return true;
}

bool Pop(LinkStack &S, int &e)
{
    if (S->next == NULL)
    {
        return false;
    }
    e = S->next->data;
    StackNode *q = S->next;
    S->next = q->next;
    free(q);
    return true;
}

bool GetTop(LinkStack S, int &e)
{
    if (S->next == NULL)
    {
        return false;
    }
    e = S->next->data;
    return true;
}