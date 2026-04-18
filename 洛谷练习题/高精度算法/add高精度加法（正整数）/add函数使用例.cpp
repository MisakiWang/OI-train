#include<bits/stdc++.h>
using namespace std;
int c[100],la,lb;
char a1[100],b1[100];
void add(char a[],char b[])//储存两个加数 
{
	memset(c,0,sizeof(c));
	gets(a1);
	gets(b1);
	la=strlen(a1);
	lb=strlen(b1);
	for(int i=1; i<=la||i<=lb;i++)
    {
        if(i<=la)
            c[i]+=a[la-i]-'0';
        if(i<=lb)
            c[i]+=b[lb-i]-'0';
        if(c[i]>=10)
        {
            c[i+1]=c[i]/10;
            c[i]%=10;
        }
    }
} 
int main()
{
	add(a1,b1);
	if(la<lb)
		la=lb;
	if(c[la+1]!=0)
		cout<<c[la+1];
	for(int i=la;i>=1;i--)
		cout<<c[i];
	return 0; 
}
