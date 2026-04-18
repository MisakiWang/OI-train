#include <bits/stdc++.h>
using namespace std;

int a[10], sum, k;
bool f[200001];

bool input()
{
    sum = 0;
    for (int i = 1; i <= 6; i++)
        scanf("%d", &a[i]), sum += a[i] * i;
    return sum;
}

bool jj()
{
    memset(f, 0, sizeof(f));
    f[0] = 1;
    for (int i = 1; i <= 6; i++)
    {
        for (int j = a[i]; j > 0; j >>= 1)
        {
            int k = (j >> 1) + (j & 1);
            for (int l = sum; l >= k * i * 2; l--)
                if (f[l - k * i * 2])
                    f[l] = 1;
        }
    }
    if (f[sum])
        return true;
    else
        return false;
}

int main()
{
    while (input())
    {
        if (k)
            printf("\n");
        printf("Collection #%d:\n", ++k);
        if (jj())
            printf("Can be divided.\n");
        else
            printf("Can't be divided.\n");
    }
}