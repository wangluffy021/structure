// 中缀表达式计算=中缀表达式转换为后缀表达式+后缀表达式计算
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

int get_priority(char op);                           // 获取运算符优先级
bool infix_to_postfix(char infix[], char postfix[]); // ***中缀表达式转换为后缀表达式
bool BracketMatch(char str[]);                       // ***判断括号是否匹配
bool postfix_compute(char postfix[], int &result);   // ***后缀表达式计算

int main()
{
    char infix[MaxSize], postfix[MaxSize];
    int result;

    cout << "请输入中缀表达式：";
    cin.getline(infix, MaxSize);

    if (infix_to_postfix(infix, postfix))
    {
        cout << "后缀表达式为：" << postfix << endl;

        // 调用后缀表达式计算
        if (postfix_compute(postfix, result))
        {
            cout << "计算结果为：" << result << endl;
        }
        else
        {
            cout << "表达式计算失败！" << endl;
        }
    }
    else
    {
        cout << "输入的中缀表达式括号不匹配！" << endl;
    }
    return 0;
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
    default:
        return 0;
    }
}

bool BracketMatch(char str[]) // 判断括号匹配
{
    SqStack<char> S;
    for (int i = 0; i < strlen(str); i++)
    {
        if (str[i] == '(' || str[i] == '[' || str[i] == '{')
        {
            S.Push(str[i]);
        }
        else if (str[i] == ')' || str[i] == ']' || str[i] == '}')
        {
            if (S.isEmpty()) // 遇到右括号时栈为空，说明不匹配
            {
                return false;
            }
            char temp;
            S.Pop(temp);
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
    return S.isEmpty();
}

bool infix_to_postfix(char infix[], char postfix[])
{
    if (!BracketMatch(infix)) // 判断括号是否匹配
    {
        return false;
    }
    SqStack<char> S;
    postfix[0] = '\0';
    for (int i = 0; i < strlen(infix); i++)
    {
        if (infix[i] == ' ') // 跳过空格
        {
            continue;
        }
        if (infix[i] == '(') // 左括号入栈
        {
            S.Push(infix[i]);
        }
        else if (infix[i] == ')') // 右括号出栈并输出，直到遇到左括号
        {
            char e;
            while (!S.isEmpty())
            {
                S.Gettop(e);
                if (e != '(')
                {
                    S.Pop(e);
                    strncat(postfix, &e, 1);  // 将字符 e 追加到 postfix 字符串的末尾，并自动添加 '\0' 结束
                    strncat(postfix, " ", 1); // 添加空格分隔符
                }
                else
                {
                    S.Pop(e);
                    break; // 弹出左括号并结束循环
                }
            }
        }
        else if (infix[i] >= '0' && infix[i] <= '9') // 操作数直接输出
        {
            while (i < strlen(infix) && infix[i] >= '0' && infix[i] <= '9') // 支持多位数
            {
                strncat(postfix, &infix[i], 1); // 将数字字符追加到 postfix 字符串的末尾，并自动添加 '\0' 结束
                i++;
            }
            strncat(postfix, " ", 1); // 添加空格分隔符
            i--;                      // 回退一步，因为外层循环会 i++
        }
        else // 运算符
        {
            char e;
            while (!S.isEmpty() && S.data[S.top] != '(' &&
                   get_priority(infix[i]) <= get_priority(S.data[S.top])) // 弹出运算符优先级高于或等于当前运算符的运算符
            {
                S.Pop(e);
                strncat(postfix, &e, 1);
                strncat(postfix, " ", 1); // 添加空格分隔符
            }
            S.Push(infix[i]);
        }
    }
    while (!S.isEmpty()) // 将栈中剩余的运算符弹出
    {
        char e;
        S.Pop(e);
        strncat(postfix, &e, 1);
        strncat(postfix, " ", 1); // 添加空格分隔符
    }
    return true;
}

bool postfix_compute(char postfix[], int &result)
{
    SqStack<int> S;

    for (int i = 0; i < strlen(postfix); i++)
    {
        if (postfix[i] == ' ') // 跳过空格
        {
            continue;
        }

        // 处理操作数（支持多位数）
        if (postfix[i] >= '0' && postfix[i] <= '9')
        {
            int num = 0;
            while (i < strlen(postfix) && postfix[i] >= '0' && postfix[i] <= '9')
            {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            S.Push(num);
            i--; // 回退一步，因为外层循环会 i++
        }
        // 处理运算符
        else if (postfix[i] == '+' || postfix[i] == '-' ||
                 postfix[i] == '*' || postfix[i] == '/')
        {
            // 检查栈中是否有足够的操作数
            if (S.isEmpty())
            {
                return false;
            }

            int b, a;
            S.Pop(b); // 右操作数

            if (S.isEmpty())
            {
                return false;
            }
            S.Pop(a); // 左操作数

            int temp;
            switch (postfix[i])
            {
            case '+':
                temp = a + b;
                break;
            case '-':
                temp = a - b;
                break;
            case '*':
                temp = a * b;
                break;
            case '/':
                if (b == 0)
                {
                    return false;
                }
                temp = a / b;
                break;
            default:
                return false;
            }
            S.Push(temp);
        }
        else
        {
            // 遇到非法字符
            return false;
        }
    }

    // 检查最终结果
    if (S.isEmpty())
    {
        printf("错误：表达式无效\n");
        return false;
    }

    S.Pop(result);

    // 检查栈中是否还有多余的操作数
    if (!S.isEmpty())
    {
        return false;
    }
    return true;
}