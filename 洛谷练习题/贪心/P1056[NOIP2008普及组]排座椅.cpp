#include <bits/stdc++.h>
using namespace std;

int m, n, k, l, d;
struct lang
{
    int id, num;
} x[1001], y[1001];

bool cmp(lang a, lang b) { return a.num > b.num; }
bool cmp1(lang a, lang b) { return a.id < b.id; }

int main()
{
    scanf("%d%d%d%d%d", &m, &n, &k, &l, &d);
    for (int i = 1, a1, b1, a2, b2; i <= d; i++)
    {
        scanf("%d%d%d%d", &a1, &b1, &a2, &b2);
        if (a1 == a2)
        {
            int o = min(b1, b2);
            x[o].id = o, x[o].num++;
        }
        if (b1 == b2)
        {
            int o = min(a1, a2);
            y[o].id = o, y[o].num++;
        }
    }
    sort(x + 1, x + 1 + n, cmp);
    sort(y + 1, y + 1 + m, cmp);
    sort(x + 1, x + 1 + l, cmp1);
    sort(y + 1, y + 1 + k, cmp1);
    for (int i = 1; i <= k; i++)
        printf("%d ", y[i].id);
    cout << endl;
    for (int i = 1; i <= l; i++)
        printf("%d ", x[i].id);
    return 0;
}
//freopen("P1056_2.in","r",stdin);
//	freopen("1.out","w",stdout);