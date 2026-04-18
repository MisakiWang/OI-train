#include <bits/stdc++.h>
using namespace std;
long long a[5000001];
void qsort(int l, int r)
{
	long long i = l, j = r, mid, p;
	mid = a[(l + r) / 2];
	while (i <= j)
	{
		while (a[i] < mid)
			i++;
		while (a[j] > mid)
			j--;
		if (i <= j)
		{
			p = a[i];
			a[i] = a[j];
			a[j] = p;
			i++;
			j--;
		}
	}
	if (l < j)
		qsort(l, j);
	if (i < r)
		qsort(i, r);
}
int main()
{
	long long n, i, k;
	cin >> n >> k;
	for (i = 0; i < n; i++)
		cin >> a[i];
	qsort(0, n - 1);
	cout << a[k];
	return 0;
}
