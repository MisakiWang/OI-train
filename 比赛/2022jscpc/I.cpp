#include <bits/stdc++.h>
using namespace std;

string s;

int main()
{
    cin >> s;
    bool f = 0;
    for (int i = 1; i < s.length(); i++)
        if (s[i] != s[i - 1])
            f = 1;
    if (f)
        cout << "0";
    else
        cout << s.length() - 1;
    return 0;
}