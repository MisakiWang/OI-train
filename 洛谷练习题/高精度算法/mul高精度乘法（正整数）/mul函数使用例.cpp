#include<bits/stdc++.h>
using namespace std;
int c[100],la,lb;
char a1[100],b1[100];
void mul(char a[],char b[])
{
	memset(c,0,sizeof(c));
	gets(a1);
	gets(b1);
	la=strlen(a1);
	lb=strlen(b1);
	for(int i=1;i<=la;i++)
    {
    	for(int j=1;j<=lb;j++)
        {
			c[i+j-1]=c[i+j-1]+(a[la-i]-'0')*(b[lb-j]-'0');
       		if(c[i+j-1]>=10)
        	{
            	c[i+j]+=c[i+j-1]/10;
            	c[i+j-1]%=10;
			}
        }
    }
}
int main()
{
	mul(a1,b1);
	int i=la+lb;
	while(c[i]==0&&i>1)
		i--;
	for(;i>=1;i--)
		cout<<c[i];
	return 0;
}
