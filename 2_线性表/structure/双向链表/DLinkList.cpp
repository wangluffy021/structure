// 双向链表

#include <bits/stdc++.h>
using namespace std;

typedef struct LNode
{
    int data;
    struct LNode *next;
    struct LNode *prior;
} LNode, *DLinkList;

bool InitList(DLinkList &L);
LNode *GetNode(DLinkList L, int i);
bool AddNode(LNode *p, int e); // 在p结点后添加data值为e的结点
int GetElem(DLinkList L, int i);
bool Insert(DLinkList &L, int i, int e);
bool Delete(DLinkList &L, int i, int &e);
bool Destroy(DLinkList &L);
bool AddtoList(DLinkList &L, int arr[], int n);

int main()
{

    return 0;
}

bool AddNode(LNode *p, int e)
{
    if (p == NULL)
    {
        return false;
    }
    LNode *s = (LNode *)malloc(sizeof(LNode));
    if (s == NULL)
    {
        return false;
    }
    s->data = e;
    s->next = p->next;
    s->prior = p;
    if (p->next != NULL)
    {
        p->next->prior = s;
    }
    p->next = s;
    return true;
}

bool InitList(DLinkList &L)
{
    L = (LNode *)malloc(sizeof(LNode));
    if (L == NULL)
    {
        return false;
    }
    L->next = NULL;
    L->prior = NULL;
    return true;
}

LNode *GetNode(DLinkList L, int i)
{
    if (i < 1)
    {
        return NULL;
    }
    LNode *p = L;
    int j = 0;
    while (j < i && p != NULL)
    {
        p = p->next;
        j++;
    }
    return p;
}

int GetElem(DLinkList L, int i)
{
    // 找到第i个结点
    LNode *p = GetNode(L, i);
    if (p == NULL)
    {
        return -1;
    }
    return p->data;
}

bool Insert(DLinkList &L, int i, int e)
{
    // 找到第i-1个结点
    LNode *p = GetNode(L, i - 1);
    if (p == NULL)
    {
        return false;
    }
    // 增加结点
    return AddNode(p, e);
}

bool Delete(DLinkList &L, int i, int &e)
{
    // 找到第i-1个结点
    LNode *p = GetNode(L, i - 1);
    // 检查前驱节点是否存在，且要删除的节点是否存在
    if (p == NULL || p->next == NULL)
    {
        return false;
    }
    // 删除结点
    LNode *q = p->next;
    e = q->data;
    if (q->next != NULL)
    {
        q->next->prior = p;
    }
    p->next = q->next;
    free(q);
    return true;
}

bool Destroy(DLinkList &L)
{
    if (L == NULL)
    {
        return true;
    }
    LNode *q = L;
    LNode *p = L->next;
    while (p != NULL)
    {
        free(q);
        q = p;
        p = p->next;
    }
    free(q);
    return true;
}

bool AddtoList(DLinkList &L, int arr[], int n)
{
    if (L == NULL)
    {
        return false;
    }
    LNode *p = L;
    // 找到最后一个结点
    while (p->next != NULL)
    {
        p = p->next;
    }
    for (int i = 0; i < n; i++)
    {
        if (AddNode(p, arr[i]))
        {
            p = p->next;
        }
        else
        {
            return false;
        }
    }
    return true;
}