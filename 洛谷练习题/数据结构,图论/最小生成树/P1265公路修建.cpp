#include <bits/stdc++.h>
using namespace std;
double x[5001], y[5001], d[5001], ans;
bool v[5001];
double juli(int a, int b) { return (x[a] - x[b]) * (x[a] - x[b]) + (y[a] - y[b]) * (y[a] - y[b]); }
int main()
{
	int n;
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		scanf("%lf%lf", &x[i], &y[i]);
	memset(d, 0x7f, sizeof(d));
	d[1] = 0;
	for (int i = 1; i <= n; i++)
	{
		int k = 0;
		for (int j = 1; j <= n; j++)
			if (!v[j] && d[j] < d[k])
				k = j;
		v[k] = 1;
		for (int j = 1; j <= n; j++)
			if (!v[j] && juli(k, j) < d[j])
				d[j] = juli(k, j);
	}
	for (int i = 1; i <= n; i++)
		ans += sqrt(d[i]);
	printf("%.2lf\n", ans);
	return 0;
}
