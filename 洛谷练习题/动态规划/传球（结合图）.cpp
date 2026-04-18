#include <bits/stdc++.h>
using namespace std;
int n, m, x, k, f[100005][30]; // ǰ���ʾ��ǰ����Ա�������Ϊ״̬
int main()
{
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		scanf("%d", &f[i][0]);				 // ��¼��ǰ����Ա����ϲ���Ķ��ѣ����������Եڶ�άΪ0
	for (int j = 1; j < 30; j++)			 // ����
		for (int i = 1; i <= n; i++)		 // ��ö�ٵ�ǰ����״̬�£���ÿһλ��Ա��ʼ���ߵ���һ����Ա
			f[i][j] = f[f[i][j - 1]][j - 1]; // ״̬ת��
	scanf("%d", &m);
	while (m--)
	{
		scanf("%d%d", &x, &k);
		int t = 0;
		while (k)
		{
			if (k & (1 << t)) // �жϴ�ʱ�ı���״̬���߻���
			{
				x = f[x][t];
				k -= 1 << t; // ������ȥ1����tλ
			}
			t++; // ö����һ��״̬
		}
		printf("%d\n", x);
	}
	return 0;
}
