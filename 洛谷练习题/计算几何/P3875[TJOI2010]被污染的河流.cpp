#include <map>
#include <set>
#include <queue>
#include <ctime>
#include <stack>
#include <deque>
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
#include <iterator>
#include <iostream>
#include <algorithm>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e6 + 4;
int n, x1, x2, y1, y2, ans, x[N << 1];

struct Line
{
    int l, r, h, mark;
    bool operator<(const Line &node) const
    {
        return h < node.h;
    }
} line[N << 1];

struct TREE
{
    struct Tree
    {
        int l, r, len, sum;
    } t[N << 2];

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
    }

    void pushup(int k)
    {
        if (t[k].sum)
            t[k].len = x[t[k].r + 1] - x[t[k].l];
        else
            t[k].len = t[ls].len + t[rs].len;
    }

    void update(int l, int r, int k, int c)
    {
        if (l >= x[t[k].r + 1] || r <= x[t[k].l])
            return;
        if (x[t[k].l] >= l && x[t[k].r + 1] <= r)
        {
            t[k].sum += c;
            pushup(k);
            return;
        }
        update(l, r, ls, c);
        update(l, r, rs, c);
        pushup(k);
    }
} T;
signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld%lld%lld%lld", &x1, &y1, &x2, &y2);
        if (x1 > x2)
            swap(x1, x2);
        if (y1 == y2)
            y1--, y2++;
        if (y1 > y2)
            swap(y1, y2);
        if (x1 == x2)
            x1--, x2++;
        x[2 * i - 1] = x1, x[2 * i] = x2;
        line[2 * i - 1] = (Line){x1, x2, y1, 1};
        line[2 * i] = (Line){x1, x2, y2, -1};
    }
    n <<= 1;
    sort(line + 1, line + 1 + n);
    sort(x + 1, x + 1 + n);
    int tot = unique(x + 1, x + 1 + n) - x - 1;
    T.build(1, tot - 1, 1);
    for (int i = 1; i < n; i++)
    {
        T.update(line[i].l, line[i].r, 1, line[i].mark);
        ans += T.t[1].len * (line[i + 1].h - line[i].h);
    }
    printf("%lld", ans);
    return 0;
}