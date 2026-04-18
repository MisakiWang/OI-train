#include <bits/stdc++.h>
using namespace std;
int hsh[501], bj, s;
struct ben
{
    int a, b;
} y[501];
bool cmp(ben x, ben y) { return x.b > y.b; }
int main()
{
    int m, n;
    cin >> m >> n;
    for (int i = 1; i <= n; i++)
        cin >> y[i].a;
    for (int i = 1; i <= n; i++)
        cin >> y[i].b;
    sort(y + 1, y + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
    {
        bj = 1;
        for (int j = y[i].a; j >= 1; j--)
            if (hsh[j] == 0)
            {
                bj = 0, hsh[j] = 1;
                break;
            }
        if (bj == 1)
        {
            for (int k = n; k >= 1; k--)
                if (hsh[k] == 0)
                {
                    hsh[k] = 1;
                    break;
                }
            s += y[i].b;
        }
    }
    cout << m - s << endl;
    return 0;
}