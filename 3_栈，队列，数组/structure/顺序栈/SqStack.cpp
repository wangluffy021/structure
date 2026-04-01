// 顺序栈
#include <bits/stdc++.h>
using namespace std;
#define MaxSize 20

typedef struct SqStack
{
    int data[MaxSize];
    int top;
} SqStack;

bool InitStack(SqStack &S);
bool Push(SqStack &S, int e);
bool Pop(SqStack &S, int &e);
bool Gettop(SqStack S, int &e);

bool InitStack(SqStack &S)
{
    S.top = -1;
    return true;
}

bool Push(SqStack &S, int e)
{
    if (S.top == MaxSize - 1)
    {
        return false;
    }
    S.top++;
    S.data[S.top] = e;
    return true;
}

bool Pop(SqStack &S, int &e)
{
    if (S.top == -1)
    {
        return false;
    }
    e = S.data[S.top];
    S.top--;
    return true;
}

bool Gettop(SqStack S, int &e)
{
    if (S.top == -1)
    {
        return false;
    }
    e = S.data[S.top];
    return true;
}

/*
模板栈
#include <bits/stdc++.h>
using namespace std;
#define MaxSize 200
template <typename T>
class SqStack
{
public:
    T data[MaxSize];
    int top;

    SqStack() { top = -1; } // 构造函数初始化栈顶指针

    bool isEmpty()
    {
        return top == -1;
    }

    bool Push(T e)
    {
        if (top == MaxSize - 1)
        {
            return false;
        }
        top++;
        data[top] = e;
        return true;
    }

    bool Pop(T &e)
    {
        if (top == -1)
        {
            return false;
        }
        e = data[top];
        top--;
        return true;
    }

    bool Gettop(T &e)
    {
        if (top == -1)
        {
            return false;
        }
        e = data[top];
        return true;
    }
};
*/