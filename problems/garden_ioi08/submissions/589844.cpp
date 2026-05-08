#include<bits/stdc++.h>
using namespace std;
#define mxn 1000003
#define rep(i,a,b) for(int i=a;i<=b;++i)
#define rept(i,a,b) for(int i=a;i<b;++i)
#define drep(i,a,b) for(int i=a;i>=b;--i)
int n,m,x,y,ans,f[mxn][3][3];
char s[mxn];

signed main() {
	cin>>n>>m;
	scanf("%s", s+1);
	rept(i,0,3)rept(j,0,3)f[n][i][j]=1;
	drep(i,n-1,1){
		rept(x,0,3){
			rept(y,0,3){
				if(x != 2)
					f[i][x][y] = f[i+1][x+1][max(y-1,0)];
				if(y != 2)
					f[i][x][y] = (f[i][x][y]+f[i+1][max(x-1,0)][y+1])%m;
			}
		}
	}
	rep(i,1,n){
		if(s[i] == 'L'){
			x++;
			y = max(y-1,0);
			if(x>2) break;
		}
		else{
			if(x!=2)
				ans=(ans+f[i][x+1][max(y-1,0)])%m;
			x = max(x-1,0);
			y++;
			if(y>2) break;
		}
	}
	cout<<(ans+1) % m;
	return 0;
}