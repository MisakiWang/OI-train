#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int a[N], f[21][N], n, m, l, r;

inline int read()
{
	int x = 0, f = 1;
	char ch = getchar();
	while (!isdigit(ch))
	{
		if (ch == '-')
			f = -1;
		ch = getchar();
	}
	while (isdigit(ch))
	{
		x = x * 10 + ch - 48;
		ch = getchar();
	}
	return x * f;
}

int main()
{

	n = read(), m = read();
	for (int i = 1; i <= n; i++)
		a[i] = read();
	for (int i = 1; i <= n; i++)
		f[0][i] = a[i];
	for (int i = 1; i <= log2(n); i++)
		for (int j = 1; j + (1 << i) - 1 <= n; j++)
			f[i][j] = max(f[i - 1][j], f[i - 1][j + (1 << i - 1)]);
	while (m--)
	{
		l = read(), r = read();
		int t = log2(r - l + 1);
		printf("%d\n", max(f[t][l], f[t][r - (1 << t) + 1]));
	}
	return 0;
}
