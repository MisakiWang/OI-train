#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 6;
int T, n, a[N], k;

struct node
{
    int w, id;
    bool operator>(const node &cnt) const
    {
        if (cnt.w == w)
            return id > cnt.id;
        return w > cnt.w;
    }

    bool operator<(const node &cnt) const
    {
        if (cnt.w == w)
            return id < cnt.id;
        return w < cnt.w;
    }
};

int main()
{
    scanf("%d", &T);
    for (int j = 1; j <= T; j++)
    {
        if (j == 1)
        {
            scanf("%d", &n);
            for (int i = 1; i <= n; i++)
                scanf("%d", &a[i]);
        }
        else
        {
            scanf("%d", &k);
            for (int i = 1, x, y; i <= k; i++)
                scanf("%d%d", &x, &y), a[x] = y;
        }
        deque<node> q1, q2;
        for (int i = 1; i <= n; i++)
            q1.push_back({a[i], i});
        int ans = 0;
        while (1)
        {
            if (q1.size() + q2.size() == 2)
            {
                ans = 1;
                break;
            }
            int x, y, id;
            x = q1.front().w, q1.pop_front();
            if (q2.empty() || !q1.empty() && q1.back() > q2.back())
                y = q1.back().w, id = q1.back().id, q1.pop_back();
            else
                y = q2.back().w, id = q2.back().id, q2.pop_back();
            node now = {y - x, id};
            if (q1.empty() || q1.front() > now)
            {
                ans = q1.size() + q2.size() + 2;
                int cnt = 0;
                while (1)
                {
                    cnt++;
                    if (q1.size() + q2.size() + 1 == 2)
                    {
                        if (cnt % 2 == 0)
                            ans--;
                        break;
                    }
                    int y, id;
                    if (q2.empty() || !q1.empty() && q1.back() > q2.back())
                        y = q1.back().w, id = q1.back().id, q1.pop_back();
                    else
                        y = q2.back().w, id = q2.back().id, q2.pop_back();
                    now = {y - now.w, id};
                    if ((q1.empty() || now < q1.front()) && (q2.empty() || now < q2.front()))
                        continue;
                    if (cnt % 2 == 0)
                        ans--;
                    break;
                }
                break;
            }
            else
                q2.push_front(now);
        }
        printf("%d\n", ans);
    }
    return 0;
}