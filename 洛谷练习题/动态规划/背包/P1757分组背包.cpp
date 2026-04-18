#include <bits/stdc++.h>
using namespace std;
int t, m, maxp;
int a[1001], b[1001], p, f[1001], c[1001][1001];
int main()
{
	cin >> t >> m;
	for (int i = 1; i <= m; i++)
	{
		cin >> a[i] >> b[i] >> p;
		c[p][++c[p][0]] = i;
		maxp = max(maxp, p);
	}
	for (int i = 1; i <= maxp; i++)
		for (int j = t; j >= 0; j--)
			for (int g = 1; g <= c[i][0]; g++)
				if (j >= a[c[i][g]])
				{
					int tmp = c[i][g];
					f[j] = max(f[j], f[j - a[tmp]] + b[tmp]);
				}
	cout << f[t];
	return 0;
}
