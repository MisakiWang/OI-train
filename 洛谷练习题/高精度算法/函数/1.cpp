#include<bits/stdc++.h>
using namespace std;
struct Node
{
	Node friend operator-(Node a, Node b)
    {
        Node c;
        c.s[0] = std::max(a.s[0], b.s[0]);
        for (int i = 1; i <= c.s[0]; i++)
        {
            c.s[i] = a.s[i] - b.s[i];
            if (c.s[i] < 0)
                c.s[i] += 10, a.s[i + 1]--;
        }
        while (c.s[c.s[0]] == 0 and c.s[0] > 1)
            c.s[0]--;
        return c;
    }
    Node friend operator*(Node a, Node b)
    {
        Node c;
        c.s[0] = a.s[0] + b.s[0] - 1;
        for (int i = 1; i <= a.s[0]; i++)
            for (int j = 1; j <= b.s[0]; j++)
                c.s[i + j - 1] += a.s[i] * b.s[j];
        for (int i = 1; i <= c.s[0]; i++)
            c.s[i + 1] += c.s[i] / 10, c.s[i] %= 10;
        if (c.s[c.s[0] + 1] > 0)
            c.s[0]++;
        return c;
    }
	Node friend operator/(Node a, Node b)
	{
        Node c, d;
        d=10;
        c.s[0] = a.s[0] - b.s[0] + 2;
        for (int i = c.s[0]; i >= 1; i--)
        {
            int tmp = i - 1;
            Node k = b;
            while (tmp >= 1)
                k = k * d, tmp--;
            while (a > k)
            {
                a = a - k;
                c.s[i]++;
            }
        }
        while (c.s[c.s[0]] == 0 and c.s[0] > 1)
            c.s[0]--;
        return c;
	}
}a,b,c;
int main()
{

    std::string x, y;
    std::cin >> x >> y;
    a = x, b = y;
    c = a / b, c.print();
    return 0;
}
