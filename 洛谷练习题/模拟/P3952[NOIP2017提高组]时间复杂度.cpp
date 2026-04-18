#include <bits/stdc++.h>
using namespace std;

const int N = 1000000;
int t, l, w;
string op, code[101];

int read(int &x, string a)
{
    int res = 0, len = a.size();
    while (a[x] < '0' || a[x] > '9' && x < a.size())
    {
        if (a[x] == 'n')
        {
            x++;
            return N;
        }
        x++;
    }
    while (a[x] >= '0' && a[x] <= '9')
        res *= 10, res += a[x] - '0', x++;
    return res;
}

int get()
{
    int res = 0, x = 3, len = op.size();
    if (op[2] == 'n')
        res = read(x, op);
    else
        res = 0;
    return res;
}

int check()
{
    int res = 0, now = 0, a, b, x, flag = -1;
    stack<int> s;
    bool ins[26] = {0}, ef[26] = {0};
    for (int i = 1; i <= l; i++)
    {
        if (code[i][0] == 'F')
        {
            int k = code[i][2] - 'a';
            if (ins[k])
                return -1;
            s.push(k);
            ins[k] = true;
            x = 4, a = read(x, code[i]), b = read(x, code[i]);
            if (b - a > 1000)
            {
                if (flag == -1)
                {
                    now++;
                    res = max(res, now);
                    ef[k] = true;
                }
            }
            if (a > b && flag == -1)
                flag = k;
        }
        if (code[i][0] == 'E')
        {
            if (s.empty())
                return -1;
            int k = s.top();
            s.pop();
            ins[k] = false;
            if (flag == k)
                flag = -1;
            if (ef[k])
                ef[k] = false, now--;
        }
    }
    if (s.size())
        return -1;
    return res;
}

int main()
{
    scanf("%d", &t);
    while (t--)
    {
        int ww;
        scanf("%d ", &l);
        getline(cin, op);
        w = get();
        for (int i = 1; i <= l; i++)
            getline(cin, code[i]);
        ww = check();
        if (ww == -1)
            printf("ERR\n");
        else
        {
            if (ww == w)
                printf("Yes\n");
            else
                printf("No\n");
        }
    }
    return 0;
}