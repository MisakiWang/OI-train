#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int T, n, q, prea[30][N], preb[30][N];
string a, b;

void solve()
{
    scanf("%d%d", &n, &q);
    cin >> a >> b;
    for (int i = 0; i < n; i++)
    {
        prea[a[i] - 'a'][i + 1] = prea[a[i] - 'a'][i] + 1;
        preb[b[i] - 'a'][i + 1] = preb[b[i] - 'a'][i] + 1;
        for (int j = 0; j < 26; j++)
        {
            if (j != a[i] - 'a')
                prea[j][i + 1] = prea[j][i];
            if (j!= b[i] - 'a')
                preb[j][i + 1] = preb[j][i];
        }
    }
    while (q--)
    {
        int l, r, ans = 0;
        scanf("%d%d", &l, &r);
        for (int i = 0; i < 26; i++)
        {
            ans += abs((prea[i][r] - prea[i][l - 1]) - (preb[i][r] - preb[i][l - 1]));
            //cout << 'a' + i << ": " << prea[i][r] - prea[i][l - 1] << " " << preb[i][r] - preb[i][l - 1] << endl;
        }
        printf("%d\n", ans / 2);
    }
}

int main()
{
    scanf("%d", &T);
    while (T--)
        solve();
}