#include <bits/stdc++.h>
using namespace std;

int n, num;
map<string, int> cnt[11], id;
string a[1001], b[1001];

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i] >> b[i];
        if (!id[a[i]])
            id[a[i]] = ++num;
    }
    for (int i = 1; i <= n; i++)
    {
        string u = a[i];
        cnt[id[u]].clear();
        cnt[id[u]][b[i]]++;
        for (int j = i + 1; j <= n;j++)
        {
            if(a[j]!=a[i])
                continue;
            cnt[id[u]][b[j]]++;
            if(cnt[id[u]][b[j]]>=2)
                break;
            if(cnt[id[u]].size()==5)
            {
                printf("PENTA KILL!");
                return 0;
            }
        }
    }
    printf("SAD:(");
    return 0;
}