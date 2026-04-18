int prime[6000010], num[100000010], tot;

void ss(int n)
{
    for (int i = 2; i <= n; i++)
    {
        if (!num[i])
            prime[++tot] = i;
        for (int j = 1; j <= tot && prime[j] * i <= n; j++)
        {
            num[prime[j] * i] = prime[j];
            if (i % prime[j] == 0)
                break;
        }
    }
}