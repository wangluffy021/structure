// 静态分配顺序表

#include <bits/stdc++.h>
using namespace std;

#define MaxSize 100
typedef struct SqList
{
    int data[MaxSize];
    int length;
} SqList;

bool InitList(SqList &L);
bool InsertList(SqList &L, int i, int e);
bool DeleteList(SqList &L, int i, int &e);

bool InitList(SqList &L)
{
    L.length = 0;
    return true;
}

bool InsertList(SqList &L, int i, int e)
{
    if (i > L.length + 1 || i < 1 || L.length >= MaxSize)
    {
        return false;
    }
    for (int j = L.length - 1; j >= i; j--)
    {
        L.data[j + 1] = L.data[j];
    }
    L.data[i - 1] = e;
    L.length++;
    return true;
}

bool DeleteList(SqList &L, int i, int &e)
{
    if (i < 1 || i > L.length)
    {
        return false;
    }
    e = L.data[i - 1];
    // 从删除位置后的第一个元素开始，依次将后续元素前移
    for (int j = i; j < L.length; j++)
    {
        L.data[j - 1] = L.data[j];
    }
    L.length--;
    return true;
}
