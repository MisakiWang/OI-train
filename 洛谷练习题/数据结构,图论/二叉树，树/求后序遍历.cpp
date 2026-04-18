#include<bits/stdc++.h>
using namespace std;
string s1,s2;
void calc(int l1,int r1,int l2,int r2)//l1，r1是s1的左边界和右边界，l2，r2同理 
{
	int m=s2.find(s1[l1]);
	if(m>l2)
		calc(l1+1,l1+m-l2,l2,m-1);//分治，递归，下同 
	if(m<r2)
		calc(l1+m-l2+1,r1,m+1,r2);
	cout<<s1[l1];//递归到底，输出 
}
int main()
{
	cin>>s1>>s2;
	calc(0,s1.length()-1,0,s2.length()-1);//从0开始存的字符 
	return 0;
}
