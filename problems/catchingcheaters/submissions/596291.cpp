#include<bits/stdc++.h>
#define F(i,a,b) for(int i=(a);i<=(b);++i)
#define dF(i,a,b) for(int i=(a);i>=(b);--i)
#define ms(a,vl) memset(a,vl,sizeof(a))
#define int long long
using namespace std;
const int N=5e3+5;
int f[N][N];
char a[N],b[N];
main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int n,m;
	cin>>n>>m>>(a+1)>>(b+1);
	F(i,1,n){
		F(j,1,m){
			f[i][j]=max(f[i][j],max(f[i][j-1]-1,f[i-1][j]-1));
			if(a[i]==b[j])f[i][j]=max(f[i][j],f[i-1][j-1]+2);
		}
	}
	int ans=0;
	F(i,1,n)F(j,1,m)ans=max(ans,f[i][j]);
	cout<<ans;
}