#include <bits/stdc++.h>
using namespace std;

struct Bignumber
{
    int x[1000], len;
    Bignumber()
    {
        memset(x, 0, sizeof(x));
        len = 1;
    }

    inline void input()
    {
        string str;
        cin >> str;
        len = str.size();
        for (int i = 1; i <= len; i++)
            x[i] = str[len - i] - '0';
    }

    inline void print()
    {
        for (int i = len; i; i--)
            printf("%d", x[i]);
    }
} a, b;

inline Bignumber fix(Bignumber a)
{
    for (int i = 1; i < a.len; i++)
    {
        if (a.x[i] < 0)
            a.x[i + 1]--, a.x[i] += 10;
        a.x[i + 1] += a.x[i] / 10;
        a.x[i] %= 10;
    }
    while (a.x[a.len] >= 10)
    {
        a.x[a.len + 1] += a.x[a.len] / 10;
        a.x[a.len] %= 10;
        a.len++;
    }
    while (!a.x[a.len] && a.len > 1)
        a.len--;
    return a;
}

inline bool operator<(Bignumber a, Bignumber b)
{
    if (a.len != b.len)
        return a.len < b.len;
    for (int i = a.len; i; i--)
        if (a.x[i] != b.x[i])
            return a.x[i] < b.x[i];
    return 0;
}

inline Bignumber operator+(Bignumber a, int b)
{
    a.x[1] += b;
    return fix(a);
}

inline Bignumber operator-(Bignumber a, Bignumber b)
{
    Bignumber c;
    c.len = max(a.len, b.len) + 1;
    for (int i = 1; i <= c.len; i++)
        c.x[i] = a.x[i] - b.x[i];
    return fix(c);
}

inline Bignumber operator*(Bignumber a, int x)
{
    for (int i = 1; i <= a.len; i++)
        a.x[i] *= x;
    return fix(a);
}

int main()
{
    a.input();
    b.x[1] = 1;
    while (b * 2 < a)
    {
        b = b * 2;
    }
    ((a - b) * 2 + 1).print();
    return 0;
}