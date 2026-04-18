#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <cstring>
#include <cstdio>
using namespace std;
int i, j, n, a[101], s[101];
int len, num;
int tot, maxn;
bool used[101], flag = 0;
void dfs(int, int, int);
int comp(int a, int b)
{
    return a > b;
}
void fit(int cnt)
{
    if (len == tot || cnt == num) //必定成功或剩下1根已定
    {
        flag = 1;
        return;
    }
    int i;
    for (i = cnt; i <= n; i++)
        if (used[i] == 0)
            break;
    used[i] = 1;
    dfs(cnt, len - a[i], i + 1);
    used[i] = 0; //回溯
}
void dfs(int cnt, int leftlen, int p)
{
    if (leftlen == 0)
    {
        fit(cnt + 1);
        return;
    }
    if (leftlen < a[n])
        return; //可行性
    for (int i = p; i <= n; i++)
        if (a[i] <= leftlen && used[i] == 0)
        {
            if (leftlen > s[i])
                return; //可行性
            used[i] = 1;
            dfs(cnt, leftlen - a[i], i + 1);
            if (flag)
                return;
            used[i] = 0;
            if (leftlen == a[i])
                return;        //the last one
            for (; i < n; i++) //剪枝3
                if (a[i] != a[i + 1])
                    break;
        }
}
int main()
{
    scanf("%d", &n);
    for (i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1, comp);
    for (i = 1; i <= n; i++)
        if (a[i] <= 50)
            break;
    //过滤
    for (j = 1; i <= n; j++, i++)
        a[j] = a[i];
    n = j - 1;
    for (i = 1; i <= n; i++)
    {
        tot += a[i];
        maxn = max(maxn, a[i]);
    }
    for (i = n; i >= 1; i--)
        s[i] = a[i] + s[i + 1];
    for (len = maxn; len <= tot; len++)
        if (tot % len == 0)
        {
            memset(used, 0, sizeof(used));
            num = tot / len;
            fit(1);
            if (flag)
            {
                printf("%d", len);
                return 0;
            }
        }
}