#include <bits/stdc++.h>
using namespace std;
int siz[30];
int get(int x)
{
    if (siz[x])
        return siz[x];
    int sum = 0;
    for (int i = 0; i < x; ++i)
        sum += get(x - i - 1) * get(i);
    return siz[x] = sum;
}
void dfs(int u, int n)
{
    if (u == 1)
    {
        cout << "X";
        return;
    }
    int l = 0, r = u - 1;
    while (n > siz[l] * siz[r])
    {
        n -= siz[l] * siz[r];
        l++;
        r--;
    }
    if (l)
    {
        printf("(");
        dfs(l, (n - 1) / siz[r] + 1);
        printf(")");
    }
    printf("X");
    if (r)
    {
        printf("(");
        dfs(r, (n - 1) % siz[r] + 1);
        printf(")");
    }
}
int main()
{
    siz[0] = 1;
    int m = 1, s;
    while (m <= 20)
    {
        siz[m] = get(m);
        m++;
    }
    while (cin >> s && s != 0)
    {
        int i = 1;
        while (s > siz[i])
            s -= siz[i], i++;
        dfs(i, s);
        cout << endl;
    }
    return 0;
}