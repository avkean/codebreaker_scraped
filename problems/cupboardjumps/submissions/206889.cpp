#include<bits/stdc++.h>
#define f(i,x,y) for(int i=x;i<=y;i++)
#define df(i,x,y) for(int i=x;i>=y;i--)
#define pb push_back
#define int long long
using namespace std;
const int N=6.1e6;
int n,c,w[N],k,b,l,r,W,L,R,v[N],mn,d[N];
set<int>s;
int h(int x){return k&1?b-x:b+x;}
int g(int x){return k&1?b-x:x-b;}
signed main()
{
	scanf("%lld%lld",&n,&c);r=c;
	f(i,1,n-2)
	{
		scanf("%lld",&w[i]);
		L=g(0),R=g(w[i]);if(L>R)swap(L,R);
		l=max(L,l),r=min(R,r);
		while(!s.empty()&&(*s.begin())<L)s.erase(s.begin());
		while(!s.empty()&&(*s.rbegin())>R)s.erase(*s.rbegin());
		if(s.empty()&&l>r)return puts("NO"),0;
		if(s.count(W=g(w[i]))||(l<=W&&W<=r)){l=0,r=v[i]=w[i];s.clear();k=b=0;continue;}
		v[i]=(l<=r?h(l):h(*s.begin()));
		k^=1,b=w[i]-b;
		s.insert(g(w[i])); 
	}
	d[n-1]=(l<=r?h(l):h(*s.begin()));
	df(i,n-2,1)
	{
		if(v[i]==w[i]||d[i+1]==w[i])d[i]=v[i];
		else d[i]=w[i]-d[i+1];
	}
	k=1;
	df(i,n-2,1){if(abs(d[i])+abs(d[i+1])!=w[i])k*=-1;d[i]*=k;}
	f(i,1,n-1)d[i]+=d[i-1],mn=min(d[i],mn);
	puts("YES");
	f(i,1,n)cout<<d[i-1]-mn<<' ';
	return 0;
}