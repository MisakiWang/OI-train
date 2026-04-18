#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 6;
string s;
char a[12] = {'E', 'F', 'B', 'F', 'B', 'D', 'E', 'F', 'B', 'F', 'B', 'D'};
long long ans;

int main()
{
    cin >> s;
    int l = s.length();
    for (int i = 0; i < l; i++)
    {
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = s[i] - 32;
        if (s[i] >= '0' && s[i] <= '9')
            s[i] = s[i] + 17;
    }
    for (int i = 0; i < l; i++)
    {
        if (i + 11 >= l)
            break;
        int c = i, j = 0;
        while (j < 12 && s[c] == a[j])
            c++, j++;
        if (j == 12)
            ans++, i = i + 11;
    }
    printf("%lld\n", ans);
    return 0;
}