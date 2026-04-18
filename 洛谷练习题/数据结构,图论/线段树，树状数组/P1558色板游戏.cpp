#include <bits/stdc++.h>
using namespace std;
int n, m, o;
int sum[400001], tag[400001];
void pushup(int p) { sum[p] = sum[p << 1] | sum[p << 1 | 1]; }
void build(int p, int l, int r)
{
    tag[p] = -1;
    if (l == r)
    {
        sum[p] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pushup(p);
}
void pushdown(int p)
{
    if (tag[p] != -1)
    {
        sum[p << 1] = 1 << (tag[p] - 1);
        sum[p << 1 | 1] = 1 << (tag[p] - 1);
        tag[p << 1] = tag[p];
        tag[p << 1 | 1] = tag[p];
        tag[p] = -1;
    }
}
void update(int p, int l, int r, int nl, int nr, int k)
{
    if (l >= nl && nr >= r)
    {
        sum[p] = 1 << (k - 1);
        tag[p] = k;
        return;
    }
    pushdown(p);
    int mid = (l + r) >> 1;
    if (mid >= nl)
        update(p << 1, l, mid, nl, nr, k);
    if (mid < nr)
        update(p << 1 | 1, mid + 1, r, nl, nr, k);
    pushup(p);
}
int find(int p, int l, int r, int nl, int nr)
{
    if (l >= nl && nr >= r)
        return sum[p];
    pushdown(p);
    int mid = (l + r) >> 1, res = 0;
    if (mid >= nl)
        res |= find(p << 1, l, mid, nl, nr);
    if (mid < nr)
        res |= find(p << 1 | 1, mid + 1, r, nl, nr);
    return res;
}
int main()
{
    int l, r, t;
    cin >> n >> m >> o;
    build(1, 1, n);
    while (o--)
    {
        char s;
        cin >> s;
        if (s == 'C')
        {
            cin >> l >> r >> t;
            if (l > r)
                swap(l, r);
            update(1, 1, n, l, r, t);
        }
        if (s == 'P')
        {
            cin >> l >> r;
            if (l > r)
                swap(l, r);
            int p = find(1, 1, n, l, r), ans = 0;
            // cout << p << endl;
            for (int i = 0; i < m; i++)
                if (p & (1 << i))
                    ans++;
            cout << ans << endl;
        }
    }
    return 0;
}