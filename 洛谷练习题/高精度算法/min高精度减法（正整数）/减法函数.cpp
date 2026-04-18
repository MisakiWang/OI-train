#include<bits/stdc++.h>
using namespace std;
int c[100],la,lb;
char a1[100],b1[100];
void min(char a[],char b[])
{
	memset(c,0,sizeof(c));
	gets(a1);
	gets(b1);
	la=strlen(a1);
	lb=strlen(b1);
	if(la<lb||(la==lb&&strcmp(a1,b1)<0))
	{
		swap(a1,b1);
		cout<<"-";
	}	
	for(int i=1; i<=la||i<=lb;i++)
    {
        if(i<=la)
            c[i]+=a[la-i]-'0';
        if(i<=lb)
            c[i]-=b[lb-i]-'0';
        if(c[i]<0)
        {
            c[i+1]--;
            c[i]+=10;
        }
    }
} //主函数中只需写输出就行了 ,记得删去前导0 
