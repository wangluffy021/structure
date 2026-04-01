// 链式队列（不含头结点，rear指针指向队尾地址而非其下一个地址）
//
#include <cstdlib>
#include <iostream>
using namespace std;

typedef struct LNode
{
    int data;
    struct LNode *next;
} LNode;

typedef struct LinkQueue
{
    LNode *front;
    LNode *rear;
} LinkQueue;

bool InitQueue(LinkQueue &L);
bool isEmpty(LinkQueue L);
bool EnQueue(LinkQueue &L, int e);
bool DeQueue(LinkQueue &L, int &e);
bool Destroy(LinkQueue &L);

int main()
{

    return 0;
}

bool InitQueue(LinkQueue &L)
{
    L.rear = L.front = NULL;
    return true;
}

bool isEmpty(LinkQueue L)
{
    if (L.front == NULL && L.rear == NULL)
    {
        return true;
    }
    return false;
}

bool EnQueue(LinkQueue &L, int e)
{
    LNode *p = (LNode *)malloc(sizeof(LNode));
    if (p == NULL)
    {
        return false;
    }
    p->data = e;
    p->next = NULL;
    if (isEmpty(L)) // 若当前为插入队列的第一个元素
    {
        L.front = p;
        L.rear = p;
    }
    else
    {
        L.rear->next = p;
        L.rear = p;
    }
    return true;
}

bool DeQueue(LinkQueue &L, int &e)
{
    if (isEmpty(L))
    {
        return false;
    }
    LNode *p = L.front;
    e = p->data;
    L.front = p->next;
    // 若当前出队为队列最后一个元素，置空rear指针
    if (L.rear == p)
    {
        L.rear = NULL;
    }
    free(p);
    return true;
}

bool Destroy(LinkQueue &L)
{
    LNode *p = L.front;
    LNode *q;

    while (p != NULL)
    {
        q = p->next;
        free(p);
        p = q;
    }
    // 重置指针
    L.front = NULL;
    L.rear = NULL;
    return true;
}

bool Gethead(LinkQueue L, int &e)
{
    if (isEmpty(L))
    {
        return false;
    }
    e = L.front->data;
    return true;
}