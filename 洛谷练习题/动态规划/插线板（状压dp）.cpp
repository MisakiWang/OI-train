#include <bits/stdc++.h>
using namespace std;
int e[17], c[17], f[1 << 17][17], d[17];
int n, ans;
int work(int x, int y)
{
	int maxn = 0;
	if (x == 0)
		return y * 100;
	for (int i = 1; i <= n; i++)
		if (d[i] & x)
			maxn = max(maxn, f[x][i] + y * c[i]);
	return maxn;
}
int main()
{
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> e[i] >> c[i];
	int sum = (1 << n) - 1;
	d[1] = 1;
	for (int i = 2; i <= n; i++)
		d[i] = d[i - 1] << 1;
	for (int i = 1; i <= sum; i++)
		for (int j = 1; j <= n; j++)
			if (d[j] & i)
				f[i][j] = max(f[i][j], work(d[j] ^ i, e[j]));
	for (int i = 1; i <= n; i++)
		ans = max(ans, f[sum][i]);
	cout << ans;
	return 0;
}
