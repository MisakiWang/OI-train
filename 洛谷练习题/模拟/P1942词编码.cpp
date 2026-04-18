#include <bits/stdc++.h>
using namespace std;
int n, sum, len, num[5005];
string s;
void dfs()
{
    sum = 0;
    memset(num, 0, sizeof(num));
    len = s.length();
    for (int i = 0; i < len; i++)
        if (s[i] == '1')
            sum += i + 1;
    if (len == n)
    {
        if (sum % (n + 1) == 0)
            printf("%s\n", s.c_str());
        else
        {
            for (int i = 0; i < len; i++)
                if (s[i] == '1' && (sum - i - 1) % (n + 1) == 0)
                {
                    s[i] = '0';
                    printf("%s\n", s.c_str());
                    return;
                }
            printf("-1\n");
        }
    }
    if (n > len)
    {
        for (int i = len - 1; i >= 0; i--)
            num[i] = num[i + 1] + (s[i] - '0');

        for (int i = 0; i <= len; i++)
            if ((sum + num[i]) % (n + 1) == 0)
            {
                s.insert(i, "0");
                printf("%s\n", s.c_str());
                return;
            }
        for (int i = 0; i <= len; i++)
            if ((sum + num[i] + i + 1) % (n + 1) == 0)
            {
                s.insert(i, "1");
                printf("%s\n", s.c_str());
                return;
            }
        printf("-1\n");
    }
    if (n < len)
    {
        for (int i = len - 1; i >= 0; i--)
            num[i] = num[i + 1] + (s[i] - '0');
        for (int i = 0; i < len; i++)
        {
            if (s[i] == '1' && (sum - num[i] - i) % (n + 1) == 0)
            {
                s.erase(i, 1);
                printf("%s\n", s.c_str());
                return;
            }
            if (s[i] == '0' && (sum - num[i]) % (n + 1) == 0)
            {
                s.erase(i, 1);
                printf("%s\n", s.c_str());
                return;
            }
        }
        printf("-1\n");
    }
}
int main()
{
    // freopen("word.in", "r", stdin);
    // freopen("word.out", "w", stdout);
    scanf("%d", &n);
    while (cin >> s)
        dfs();
}