#include <bits/stdc++.h>
using namespace std;
double a[2001][2001], dis[2001], minn;
int n, m, k, x, y, f[2001], j;
int main()
{
	cin >> n >> m;
	for (int i = 1; i <= m; i++)
	{
		cin >> j >> k;
		cin >> a[j][k];
		a[j][k] = (100 - a[j][k]) / 100;
		a[k][j] = a[j][k];
	}
	cin >> x >> y;
	for (int i = 1; i <= n; i++)
		dis[i] = a[x][i];
	dis[x] = 1;
	f[x] = 1;
	for (int i = 1; i <= n - 1; i++) // for(int i=1;i<=n;i++)Ҳ��
	{
		minn = 0;
		for (int j = 1; j <= n; j++)
			if (f[j] == 0 && dis[j] > minn)
			{
				k = j;
				minn = dis[j];
			}
		f[k] = 1;
		if (k == y)
			break;
		for (int j = 1; j <= n; j++)
			if (f[j] == 0 && dis[k] * a[k][j] > dis[j])
				dis[j] = dis[k] * a[k][j];
	}
	printf("%0.8lf", 100 / dis[y]);
	return 0;
}
