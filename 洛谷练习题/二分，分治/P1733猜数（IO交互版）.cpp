#include <bits/stdc++.h>
using namespace std;

extern "C" int Seniorious(int);

extern "C" int Chtholly(int n)
{
    int l = 1, r = n, ans = 1, res;
    while (l <= r)
    {
        int mid = (l + r) >> 1;
        res = Seniorious(mid);
        if (res < 0)
            l = mid + 1;
        else
            ans = mid, r = mid - 1;
    }
    return ans;
}