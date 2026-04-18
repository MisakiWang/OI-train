#include <bits/stdc++.h>
using namespace std;
char a[1000001];
int p[1000001], la;
void pre()
{
    p[1] = 0;
    int j = 0;
    for (int i = 1; i <= la; i++)
    {
        while (j > 0 && a[j + 1] != a[i + 1])
            j = p[j];
        if (a[j + 1] == a[i + 1])
            ++j;
        p[i + 1] = j;
    }
}
int main()
{
    for (;;)
    {
        cin >> a + 1;
        if (a[1] == '.')
            break;
        la = strlen(a + 1);
        pre();
        if (la % (la - p[la]) == 0)
            cout << la / (la - p[la]) << endl;
        else
            cout << 1 << endl;
    }
    return 0;
}