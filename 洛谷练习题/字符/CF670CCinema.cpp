#include <bits/stdc++.h>
using namespace std;

int n, m, ans = 1, max1, max2;
map<string, int> mp;

struct film
{
    string p, z;
} f[2000001];

int main()
{
    cin >> n;
    string a, b;
    for (int i = 1; i <= n; i++)
    {
        cin >> a;
        mp[a]++;
    }
    cin >> m;
    for (int i = 1; i <= m; i++)
        cin >> f[i].p;
    for (int i = 1; i <= m; i++)
    {
        cin >> f[i].z;
        if (mp[f[i].p] > max1)
        {
            max2 = mp[f[i].z];
            max1 = mp[f[i].p];
            ans = i;
        }
        else if (mp[f[i].z] > max2 && mp[f[i].p] == max1)
        {
            max2 = mp[f[i].z];
            ans = i;
        }
    }
    cout << ans << endl;
}