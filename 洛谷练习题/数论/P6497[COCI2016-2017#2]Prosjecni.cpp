#include <bits/stdc++.h>
using namespace std;

int a[105], N, cnt;

int main()
{
    scanf("%d", &N);
    if (N % 2)
    {
        for (int i = 1; i <= N; i++)
        {
            for (int j = 1; j <= N; j++)
                printf("%d ", ++cnt);
            cout << endl;
        }
    }
    else
    {
        if (N == 2)
        {
            puts("-1");
            return 0;
        }
        else
        {
            int t = (N - 1) * N / 2;
            for (int i = 1; i < N; i++)
                a[i] = i;
            a[N] = t;
            for (int i = 1; i < N; i++)
            {
                for (int j = 1; j <= N; j++)
                {
                    printf("%d ", a[j]);
                    a[j] += t;
                }
                cout << endl;
            }
            int tmp = 1 + (N - 2) * (N + 1) / 2 * t - a[1];
            for (int i = 1; i <= N; i++)
                printf("%d ", a[i] + tmp);
            cout << endl;
        }
    }
    return 0;
}