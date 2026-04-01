// 括号匹配
#include <bits/stdc++.h>
using namespace std;
#define MaxSize 20

typedef struct SqStack
{
    char data[MaxSize];
    int top;
} SqStack;

bool InitStack(SqStack &S);
bool Push(SqStack &S, char e);
bool Pop(SqStack &S, char &e);
bool Gettop(SqStack S, char &e);
bool isEmpty(SqStack S);

bool BracketMatch(char str[]);

bool InitStack(SqStack &S)
{
    S.top = -1;
    return true;
}

bool isEmpty(SqStack S)
{
    if (S.top == -1)
    {
        return true;
    }
    return false;
}

bool Push(SqStack &S, char e)
{
    if (S.top == MaxSize - 1)
    {
        return false;
    }
    S.top++;
    S.data[S.top] = e;
    return true;
}

bool Pop(SqStack &S, char &e)
{
    if (S.top == -1)
    {
        return false;
    }
    e = S.data[S.top];
    S.top--;
    return true;
}

bool Gettop(SqStack S, char &e)
{
    if (S.top == -1)
    {
        return false;
    }
    e = S.data[S.top];
    return true;
}

// 判断括号匹配
// 遇到左括号入栈，遇到右括号则出栈并判断是否匹配，最后判断栈是否为空
bool BracketMatch(char str[])
{
    SqStack S;
    InitStack(S);
    for (int i = 0; i < strlen(str); i++)
    {
        if (str[i] == '(' || str[i] == '[' || str[i] == '{')
        {
            Push(S, str[i]);
        }
        else if (str[i] == ')' || str[i] == ']' || str[i] == '}')
        {
            if (isEmpty(S)) // 遇到右括号时栈为空，说明不匹配
            {
                return false;
            }
            char temp;
            Pop(S, temp);
            if (str[i] == ')' && temp != '(')
            {
                return false;
            }
            if (str[i] == ']' && temp != '[')
            {
                return false;
            }
            if (str[i] == '}' && temp != '{')
            {
                return false;
            }
        }
    }
    return isEmpty(S);
}