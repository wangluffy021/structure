// 中缀表达式、前缀表达式、后缀表达式
/*
依次处理：
1.判断字符串括号匹配
2.左括号直接入栈，右括号出栈并输出，直到遇到左括号
3.操作数直接输出
4.运算符弹出优先级高于或等于当前运算符的运算符，并将当前运算符入栈
5.最后将栈中剩余的运算符弹出
*/
#include <bits/stdc++.h>
using namespace std;
#define MaxSize 20

typedef struct SqStack
{
    char data[MaxSize];
    int top;
} SqStack;

bool InitStack(SqStack &S);                          // 初始化栈
bool Push(SqStack &S, char e);                       // 入栈
bool Pop(SqStack &S, char &e);                       // 出栈
bool Gettop(SqStack S, char &e);                     // 获取栈顶元素
bool isEmpty(SqStack S);                             // 判断栈是否为空
int get_priority(char op);                           // 获取运算符优先级
bool infix_to_postfix(char infix[], char postfix[]); // 中缀表达式转换为后缀表达式
bool BracketMatch(char str[]);                       // 判断括号是否匹配

int main()
{
    char infix[MaxSize], postfix[MaxSize];
    cout << "请输入中缀表达式：";
    cin.getline(infix, MaxSize);
    if (infix_to_postfix(infix, postfix))
    {
        cout << "后缀表达式为：" << postfix << endl;
    }
    else
    {
        cout << "输入的中缀表达式括号不匹配！" << endl;
    }
    return 0;
}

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

int get_priority(char op)
{
    switch (op)
    {
    case '+':
    case '-':
        return 1;
    case '*':
    case '/':
        return 2;
    case '^': // 幂运算
        return 3;
    default:
        return 0;
    }
}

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

bool infix_to_postfix(char infix[], char postfix[])
{
    if (!BracketMatch(infix)) // 判断括号是否匹配
    {
        return false;
    }
    SqStack S;
    InitStack(S);
    postfix[0] = '\0';
    for (int i = 0; i < strlen(infix); i++)
    {
        if (infix[i] == ' ') // 跳过空格
        {
            continue;
        }
        if (infix[i] == '(') // 左括号入栈
        {
            Push(S, infix[i]);
        }
        else if (infix[i] == ')') // 右括号出栈并输出，直到遇到左括号
        {
            char e;
            while (!isEmpty(S))
            {
                Gettop(S, e);
                if (e != '(')
                {
                    Pop(S, e);
                    strncat(postfix, &e, 1); // 将字符 e 追加到 postfix 字符串的末尾，并自动添加 '\0' 结束
                }
                else
                {
                    Pop(S, e);
                    break; // 弹出左括号并结束循环
                }
            }
        }
        else if ((infix[i] >= '0' && infix[i] <= '9') || (infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z')) // 操作数直接输出
        {
            strncat(postfix, &infix[i], 1);
        }
        else // 运算符
        {
            char e;
            while (!isEmpty(S) && get_priority(infix[i]) <= get_priority(S.data[S.top])) // 弹出运算符优先级高于或等于当前运算符的运算符
            {
                Pop(S, e);
                strncat(postfix, &e, 1);
            }
            Push(S, infix[i]);
        }
    }
    while (!isEmpty(S)) // 将栈中剩余的运算符弹出
    {
        char e;
        Pop(S, e);
        strncat(postfix, &e, 1);
    }
    return true;
}
