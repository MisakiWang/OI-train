#include <bits/stdc++.h>
using namespace std;

int T, n, op[50];

int main()
{
    scanf("%d", &T);
    for (int i = 1; i <= 31; i++)
        op[i] = (long long)(1 << i) - 1;
    while (T--)
    {
        scanf("%d", &n);
        string ans;
        bool f = 0;
        while (n)
        {
            int k = 0;
            for (int i = 31; i >= 1; i--)
            {
                if (op[i] <= n)
                {
                    k = i;
                    break;
                }
            }
            // cout << op[k] << " " << n << endl;
            if (!f)
            {
                for (int i = 1; i <= k; i++)
                    ans = ans + 'a';
                cout << ans << " " << k << endl;
                ans = 'h' + ans;
                n -= op[k];
                f = 1;
                continue;
            }

            int cnt = 0;
            for (int i = ans.length() - 1; i >= 0; i--)
            {
                if (ans[i] == 'a')
                    cnt++;
                if (cnt == k)
                {
                    ans.append(i, 'h');
                    break;
                }
            }
            n -= op[k];
        }
        cout << "nunhehhe" << ans << "\n";
    }
}