
#include <iostream>
#include <string>
using namespace std;

int index(string S, string T);
int KMP(string S, string T, int next[]);

// 时间复杂度：O(m*n)，其中m和n分别是字符串S和T的长度。
int index(string S, string T)
{
    int i = 1, j = 1;
    while (i <= S.length() && j <= T.length())
    {
        if (S[i] == T[j])
        {
            i++;
            j++;
        }
        else
        {
            i = i - j + 2;
            j = 1;
        }
    }
    if (j > T.length())
        return i - T.length();
    else
        return 0;
}

// 时间复杂度：O(m+n)，其中m和n分别是字符串S和T的长度。
// next数组基于T匹配字符串得到，一般考察手算
int KMP(string S, string T, int next[])
{
    int i = 1, j = 1;
    while (i <= S.length() && j <= T.length())
    {
        if (j == 0 || S[i] == T[j])
        {
            i++;
            j++;
        }
        else
        {
            j = next[j]; // next[j]表示当T[j]与S[i]不匹配时，T中下一个比较的位置。
        }
    }
    if (j > T.length())
        return i - T.length();
    else
        return 0;
}