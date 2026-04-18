#include <bits/stdc++.h>
using namespace std;
int f[201][201], s[201];
int n, m, q;
void floyed(int k)
{
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			if (f[i][j] > f[i][k] + f[k][j])
				f[i][j] = f[i][k] + f[k][j];
}
int main()
{
	cin >> n >> m;
	for (int i = 0; i <= n - 1; i++)
		cin >> s[i];
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			f[i][j] = 1e9;
	for (int i = 1; i <= m; i++)
	{
		int a, b, c;
		cin >> a >> b >> c;
		f[a][b] = f[b][a] = c;
	}
	for (int i = 0; i < n; i++)
		f[i][i] = 0;
	cin >> q;
	int now = 0;
	while (q--)
	{
		int x, y, z;
		cin >> x >> y >> z;
		while (s[now] <= z && now < n)
		{
			floyed(now);
			now++;
		}
		if (z < s[x] || z < s[y])
		{
			cout << -1 << endl;
			continue;
		}
		if (f[x][y] == 1e9)
		{
			cout << -1 << endl;
			continue;
		}
		else
		{
			cout << f[x][y] << endl;
			continue;
		}
	}
	return 0;
}
