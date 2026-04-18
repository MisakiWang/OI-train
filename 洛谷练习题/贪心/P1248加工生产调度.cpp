#include <bits/stdc++.h>
using namespace std;
int ans[1005], n, k, t, a[1001], b[1001], m[1001], s[1001];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    for (int i = 1; i <= n; i++)
        m[i] = min(a[i], b[i]), s[i] = i;
    for (int i = 1; i <= n - 1; i++)
        for (int j = i + 1; j <= n; j++)
            if (m[i] > m[j])
                swap(m[i], m[j]), swap(s[i], s[j]);
    t = n;
    for (int i = 1; i <= n; i++)
        if (m[i] == a[s[i]])
            ans[++k] = s[i];
        else
            ans[t--] = s[i];
    k = 0;
    t = 0;
    for (int i = 1; i <= n; i++)
    {
        k += a[ans[i]];
        if (t < k)
            t = k;
        t += b[ans[i]];
    }
    cout << t << endl;
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";
    return 0;
}
