#include <bits/stdc++.h>
using namespace std;
int c[100]; // ��������������С�ɼ���λ������
int lx, ly, lc;
void add(int a[], int b[]) // ������������
{
	int s = 0;
	lc = 1; // Ҫ�������ڵ���λ�Ǵ�1��ʼ ,lcָ��ʱ���ڽ�����ĸ���λ��
	while (lc <= lx || lc <= ly)
	{
		c[lc] = a[lc] + b[lc] + s;
		s = c[lc] / 10;
		c[lc] %= 10;
		lc++;
	}
	c[lc] = s;
	if (c[lc] == 0)
		lc--;
}
