#include <bits/stdc++.h>
using namespace std;

map<string, int> p;
string s;
int n, ans, num;

int main()
{
    scanf("%d", &n);
    while (n--)
    {
        cin >> s;
        if (!p[s])
            p[s] = ++num;
    }
    printf("%d", num);
    return 0;
}