#include <bits/stdc++.h>
using namespace std;
bool v[30001];
struct line
{
    int e, b, t;
} d[5001];
bool cmp(line x, line y) { return x.e < y.e; }
int main()
{
    int n, h, k, ans = 0;
    cin >> n >> h;
    for (int i = 1; i <= h; i++)
        cin >> d[i].b >> d[i].e >> d[i].t;
    sort(d + 1, d + 1 + h, cmp);
    for (int i = 1; i <= h; i++)
    {
        k = 0;
        for (int j = d[i].b; j <= d[i].e; j++)
            if (v[j])
                k++;
        if (k >= d[i].t)
            continue;
        for (int j = d[i].e; j >= d[i].b; j--)
            if (!v[j])
            {
                v[j] = 1;
                k++;
                ans++;
                if (k == d[i].t)
                    break;
            }
    }
    cout << ans;
    return 0;
}