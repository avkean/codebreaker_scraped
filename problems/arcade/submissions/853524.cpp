#include<bits/stdc++.h>
using namespace std;
const int N=5e5+1;
int n,m,dp[N];
struct st{
	int t,a;
}p[N];
bool cmp(const st&x,const st&y){
	if(x.t!=y.t) return x.t>y.t;
	return x.a>y.a;
}
int main(){
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>p[i].t;
	}
	for(int i=1;i<=m;i++) cin>>p[i].a;
	for(int i=1;i<=m;i++){
		int x=p[i].t,y=p[i].a;
		p[i].t=x+y;
		p[i].a=x-y;
	}
	sort(p+1,p+1+m,cmp);
	int cur=0;
	for(int i=1;i<=m;i++){
		int pp=lower_bound(dp+1,dp+1+cur,p[i].a)-dp;
		dp[pp]=p[i].a;
		if(pp>cur) cur++;
		
	}
	cout<<cur;
	return 0;
}