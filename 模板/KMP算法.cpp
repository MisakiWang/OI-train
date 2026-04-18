#include <bits/stdc++.h>
using namespace std;

const int N=1e6+6;
int p[N];
char a[N], b[N];

int main()
{
    cin >> a + 1;
    cin >> b + 1;
    int j = 0;
    int la = strlen(a + 1);
    int lb = strlen(b + 1);
    for (int i = 1; i < lb; i++)
    {
        while (j > 0 && b[j + 1] != b[i + 1])
            j = p[j];
        if (b[i + 1] == b[j + 1])
            ++j;
        p[i + 1] = j;
    }
    j = 0;
    for (int i = 0; i < la; i++)
    {
        while (j > 0 && b[j + 1] != a[i + 1])
            j = p[j];
        if (b[j + 1] == a[i + 1])
            ++j;
        if (j == lb)
        {
            cout << i + 2 - lb << endl;
            j = p[j];
        }
    }
    for (int i = 1; i <= lb; i++)
        cout << p[i] << " ";
    return 0;
}