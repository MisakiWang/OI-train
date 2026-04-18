#include <bits/stdc++.h>
using namespace std;
char a[100001];
map<string, int> s; // �����ڹ�ϣ
int main()
{
	int n, k, ans = 0;
	cin >> n >> k;
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	for (int i = 1; i <= n - k + 1; i++)
	{
		string b = "";
		for (int j = i; j <= i + k - 1; j++)
			b += a[j];
		s[b]++; // ͳ���Ӵ����ָ���
		ans = max(ans, s[b]);
	}
	cout << ans;
	return 0;
}
