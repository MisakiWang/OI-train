#include <bits/stdc++.h>
using namespace std;
int v, u, k, t;
int a[201], b[201], c[201];
int f[201][201];
string ans[1001][1001];
int main()
{
	cin >> v >> u >> k;
	for (int i = 1; i <= k; i++)
		cin >> a[i] >> b[i] >> c[i];
	for (int i = 1; i <= k; i++)
		for (int j = v; j >= a[i]; j--)
			for (int l = u; l >= b[i]; l--)
			{
				if (f[j][l] < f[j - a[i]][l - b[i]] + c[i])
				{
					f[j][l] = f[j - a[i]][l - b[i]] + c[i];
					ans[j][l] = ans[j - a[i]][l - b[i]] + char(i);
				}
			}
	cout << f[v][u] << endl;
	for (long long i = 0; i < ans[v][u].size(); i++)
	{
		long long temp = ans[v][u][i];
		cout << temp << " ";
	}
	return 0;
}
