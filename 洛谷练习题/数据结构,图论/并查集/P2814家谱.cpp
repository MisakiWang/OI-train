#include<bits/stdc++.h>
using namespace std;
map<string,string> p;
string find(string k){return p[k]=(p[k]==k?k:find(p[k]));}
int main()
{
	char ch;string a,b;cin>>ch;
	while(ch!='$')
	{
		cin>>a;
		if(ch=='#'){b=a;if(p[a]=="")p[a]=a;}
		else if(ch=='+')p[a]=b;
		else cout<<a<<" "<<find(a)<<endl;
		cin>>ch;
	}
	return 0;
}
