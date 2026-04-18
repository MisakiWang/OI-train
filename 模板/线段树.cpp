#include <bits/stdc++.h>
#define maxn 1000001
#define int long long
using namespace std;
int ans[maxn << 2], mul[maxn << 2], a[maxn], n, m, g, mod, add[maxn << 2];
int left(int x) { return x << 1; }
int right(int x) { return x << 1 | 1; }
void f(int l, int r, int p, int k1, int k2) { add[p] = (add[p] * k2 + k1) % mod, mul[p] = mul[p] * k2 % mod, ans[p] = ans[p] * k2 % mod, ans[p] = (ans[p] + k1 * (r - l + 1)) % mod; }
void push_up(int p) { ans[p] = (ans[left(p)] + ans[right(p)]) % mod; }
void push_down(int l, int r, int p)
{
	int mid = (l + r) >> 1;
	f(l, mid, left(p), add[p], mul[p]);
	f(mid + 1, r, right(p), add[p], mul[p]);
	add[p] = 0;
	mul[p] = 1;
}
void build(int l, int r, int p)
{
	add[p] = 0;
	mul[p] = 1;
	if (l == r)
	{
		ans[p] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, left(p));
	build(mid + 1, r, right(p));
	push_up(p);
}
void update2(int nl, int nr, int l, int r, int p, int k)
{
	if (nl <= l && r <= nr)
	{
		ans[p] = (ans[p] + k * (r - l + 1)) % mod;
		add[p] = (add[p] + k) % mod;
		return;
	}
	push_down(l, r, p);
	int mid = (l + r) >> 1;
	if (nl <= mid)
		update2(nl, nr, l, mid, left(p), k);
	if (nr > mid)
		update2(nl, nr, mid + 1, r, right(p), k);
	push_up(p);
}
void update1(int nl, int nr, int l, int r, int p, int k)
{
	if (nl <= l && r <= nr)
	{
		ans[p] = ans[p] * k % mod;
		add[p] = add[p] * k % mod;
		mul[p] = mul[p] * k % mod;
		return;
	}
	push_down(l, r, p);
	int mid = (l + r) >> 1;
	if (nl <= mid)
		update1(nl, nr, l, mid, left(p), k);
	if (nr > mid)
		update1(nl, nr, mid + 1, r, right(p), k);
	push_up(p);
}
int find(int nl, int nr, int l, int r, int p)
{
	int sum = 0;
	if (nl <= l && nr >= r)
		return ans[p] % mod;
	int mid = (r + l) >> 1;
	push_down(l, r, p);
	if (nl <= mid)
		sum += find(nl, nr, l, mid, left(p));
	if (nr > mid)
		sum += find(nl, nr, mid + 1, r, right(p));
	return sum % mod;
}
signed main()
{
	int c, d, e, x, y;
	scanf("%lld%lld%lld", &n, &m, &mod);
	for (int i = 1; i <= n; i++)
		scanf("%lld", &a[i]);
	build(1, n, 1);
	for (int i = 1; i <= m; i++)
	{
		scanf("%lld", &g);
		if (g == 1)
		{
			scanf("%lld%lld%lld", &c, &d, &e);
			update1(c, d, 1, n, 1, e);
		}
		if (g == 2)
		{
			scanf("%lld%lld%lld", &c, &d, &e);
			update2(c, d, 1, n, 1, e);
		}
		if (g == 3)
		{
			scanf("%lld%lld", &x, &y);
			printf("%lld\n", find(x, y, 1, n, 1));
		}
	}
	return 0;
}