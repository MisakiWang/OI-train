#include <bits/stdc++.h>
using namespace std;
char s[100001];
long long qp[100001], q[100001];
int n, m, a, b, c, d, ans;
const int ha = 133331, mod = 1e9 + 7;
int Hash(int l, int r) // ���Ӵ��Ĺ�ϣ
{
	return (long long)(q[r] - (long long)q[l - 1] * qp[r - l + 1] % mod + mod) % mod;
}
bool check(int x) // �ж��Ƿ���ͬ
{
	if (Hash(a, a + x - 1) == Hash(c, c + x - 1))
		return true;
	return false;
}
int main()
{
	scanf("%d%d", &n, &m);
	scanf("%s", s + 1);
	qp[0] = 1;
	for (int i = 1; i <= n; i++) // Ԥ������ϣֵ������ǰ׺�ͣ�
	{
		qp[i] = (long long)qp[i - 1] * ha % mod;
		q[i] = (long long)((long long)q[i - 1] * ha % mod + s[i]) % mod;
	}
	for (int i = 1; i <= m; i++)
	{
		int ans = 0;
		scanf("%d%d%d%d", &a, &b, &c, &d);
		if (a == c && b == d)
		{
			cout << b - a + 1 << endl;
			continue;
		}
		int l = 0, r = min(b - a + 1, d - c + 1);
		while (l <= r) // ���ִ�
		{
			int mid = (l + r) / 2;
			if (check(mid))
			{
				l = mid + 1;
				ans = mid;
			}
			else
				r = mid - 1;
		}
		cout << ans << endl;
	}
	return 0;
}
