#include <bits/stdc++.h>
using namespace std;

string a;
int t;

int main()
{
    scanf("%d", &t);
    while (t--)
    {
        cin >> a;
        int l = a.length();
        if (l != 11)
        {
            printf("NoNoNo\n");
            continue;
        }
        bool f = 0;
        for (int i = 0; i < l; i++)
            if (a[i] < '0' || a[i] > '9')
            {
                printf("NoNoNo\n");
                f = 1;
                break;
            }
        if (f)
            continue;
        char s[4];
        for (int i = 0; i <= 2; i++)
            s[i] = a[i];
        // cout << strcmp(s, "133") << endl;
        if (!strcmp(s, "133") || !strcmp(s, "149") || !strcmp(s, "153") || !strcmp(s, "173") || !strcmp(s, "177") || !strcmp(s, "180") || !strcmp(s, "181") || !strcmp(s, "189") || !strcmp(s, "199"))
        {
            printf("ChinaTelecom\n");
            continue;
        }
        if (!strcmp(s, "130") || !strcmp(s, "131") || !strcmp(s, "132") || !strcmp(s, "145") || !strcmp(s, "155") || !strcmp(s, "156") || !strcmp(s, "166") || !strcmp(s, "171") || !strcmp(s, "175") || !strcmp(s, "176") || !strcmp(s, "185") || !strcmp(s, "186") || !strcmp(s, "166"))
        {
            printf("ChinaUnicom\n");
            continue;
        }
        if (!strcmp(s, "134") || !strcmp(s, "135") || !strcmp(s, "136") || !strcmp(s, "137") || !strcmp(s, "138") || !strcmp(s, "139") || !strcmp(s, "147") || !strcmp(s, "150") || !strcmp(s, "151") || !strcmp(s, "152") || !strcmp(s, "157") || !strcmp(s, "158") || !strcmp(s, "159") || !strcmp(s, "172") || !strcmp(s, "178") || !strcmp(s, "182") || !strcmp(s, "183") || !strcmp(s, "184") || !strcmp(s, "187") || !strcmp(s, "188") || !strcmp(s, "198"))
        {
            printf("ChinaMobile\n");
            continue;
        }
        printf("NoNoNo\n");
    }
    return 0;
}
// 133,149,153,173,177,180,181,189,199.
// 130,131,132,145,155,156,166,171,175,176,185,186,166.
// 134,135,136,137,138,139,147,150,151,152,157,158,159,172,178,182,183,184,187, 188, 198