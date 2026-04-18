#include<bits/stdc++.h>
using namespace std;
int main()
{
	char a1[100],b1[100];
	int a[100],b[100],c[100],lena,lenb,lenc,i,x;//数组大小由数入数字的位数决定。lena,b指每个数组内数据的长度,lenc起类似指针的作用，来控制数位
	memset(a,0,sizeof(a));
	memset(b,0,sizeof(b));
	memset(c,0,sizeof(c)); 
	gets(a1);
	gets(b1);
	lena=strlen(a1);
	lenb=strlen(b1);
	for(i=0;i<=lena-1;i++)
		a[lena-i]=a1[i]-48;//或者写为a[lena-i]=a1[i]-"0"
	for(i=0;i<=lenb-1;i++)
		b[lenb-i]=b1[i]-48;//把两个数分别放入a,b数组中，倒序 
	lenc=1;//把lenc放入第一位中 
	x=0;//x用来储存进位的数字
	while(lenc<=lena||lenc<=lenb)//lenc不能超过两数的最大数位
	{
		c[lenc]=a[lenc]+b[lenc]+x;//两数相加并且加上上一位的进数
		x=c[lenc]/10;//x储存了每位运算后的进数
		c[lenc]%=10;//这是每位的运算结果，储存在c数组的每一位上，倒序
		lenc++;//把lenc下移一位，计算下一位 
	} 
	c[lenc]=x;//如果a,b的最高位的和有进数，则最高位的下一位也就是此时的lenc位上加进数 
	if(c[lenc]==0)
		lenc--;//如果最高位没有进数，则lenc返回到a,b的最高位上来
	for(i=lenc;i>=1;i--)
		cout<<c[i];//倒序输出，回归正序 
	cout<<endl;//可删 
	return 0; 
}

