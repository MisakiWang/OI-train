#include <bits/stdc++.h>
using namespace std;
int d[200][3], dis[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}}, flag, f;
char m[101];
int n, xx, yy, a, h, t;
int main()
{
    while (cin >> n && n != 0)
    {
        scanf("%s", &m);
        flag = 0;
        d[1][1] = 25;
        d[1][2] = 11;
        for (int i = 2; i <= 20; i++)
        {
            d[i][1] = 25;
            d[i][2] = i + 10;
        }
        h = 20, t = 1;
        for (int i = 0; i < n; i++)
        {
            switch (m[i])
            {
            case 'E':
                f = 0;
                break;
            case 'W':
                f = 1;
                break;
            case 'S':
                f = 2;
                break;
            case 'N':
                f = 3;
                break;
            }
            xx = d[h][1] + dis[f][0];
            yy = d[h][2] + dis[f][1];
            if (xx <= 0 || xx > 50 || yy <= 0 || yy > 50)
            {
                flag = 1;
                a = i + 1;
                break;
            }
            t++;
            for (int j = t; j <= h - 1; j++)
                if (d[j][1] == xx && d[j][2] == yy)
                {
                    flag = 2;
                    a = i + 1;
                    break;
                }
            if (flag == 2)
                break;
            d[++h][1] = xx;
            d[h][2] = yy;
        }
        if (flag == 0)
            printf("The worm successfully made all %d moves.\n", n);
        if (flag == 1)
            printf("The worm ran off the board on move %d.\n", a);
        if (flag == 2)
            printf("The worm ran into itself on move %d.\n", a);
    }
    return 0;
}