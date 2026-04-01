// 动态分配顺序表

#include <bits/stdc++.h>
using namespace std;

typedef struct SeqList
{
    int *data;
    int length;
} SeqList;

#define InitSize 100
bool InitList(SeqList &L);
bool InsertList(SeqList &L, int i, int e);
bool DeleteList(SeqList &L, int i, int &e);
bool IncreaseSize(SeqList &L, int newSize);

bool InitList(SeqList &L)
{
    L.data = (int *)malloc(sizeof(int) * InitSize);
    if (L.data == NULL)
    {
        return false;
    }
    L.length = 0;
    return true;
}

bool InsertList(SeqList &L, int i, int e)
{
    if (i > L.length + 1 || i < 1 || L.length >= InitSize)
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

bool DeleteList(SeqList &L, int i, int &e)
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

bool IncreaseSize(SeqList &L, int newSize)
{
    if (newSize <= L.length)
    {
        return false;
    }
    int *newdata = (int *)malloc(sizeof(int) * newSize);
    if (newdata == NULL)
    {
        return false;
    }
    for (int i = 0; i < L.length; i++)
    {
        newdata[i] = L.data[i];
    }
    free(L.data);
    L.data = newdata;
    return true;
}
