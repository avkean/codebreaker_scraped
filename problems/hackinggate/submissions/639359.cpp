//cnblogs
#include <bits/stdc++.h>
using namespace std;
bool ckmin(int& a, int b){ return b < a ? a = b, true : false; }
const int MAXN=1e4;
const int MAXM=100;
const int MAXK=20;
const int MAXP=1<<20;
const int INF=0x3f3f3f3f;
int n,k,m,a[MAXN+5],b[MAXN+5],l[MAXM+5],id[MAXN+5],pos[MAXK+5];
int dis[MAXN+5],d[MAXK+5][MAXK+5],cnt;
void bfs(int s){
	queue<int> q;memset(dis,-1,sizeof(dis));
	dis[s]=d[id[s]][id[s]]=0;q.push(s);
	while(!q.empty()){
		int x=q.front();q.pop();
		if(id[x]) d[id[s]][id[x]]=dis[x];
		for(int i=1;i<=m;i++){
			if(x+l[i]<=n+1){
				if(!~dis[x+l[i]]) dis[x+l[i]]=dis[x]+1,q.push(x+l[i]);
			} if(x-l[i]>=1){
				if(!~dis[x-l[i]]) dis[x-l[i]]=dis[x]+1,q.push(x-l[i]);
			}
		}
	}
}
int dp[MAXP+5],x[MAXK];
int main(){
	scanf("%d%d%d",&n,&k,&m);
	for(int i=1;i<=k;i++) scanf("%d",&x[i]);
	for(int i=1;i<=m;i++) scanf("%d",&l[i]);
	for(int i=1;i<=k;i++){
        if(i==1 || x[i-1]+1!=x[i]){
            id[x[i]]=++cnt,pos[cnt]=x[i];
        }
        if(i==k || x[i]+1!=x[i+1]){
            id[x[i]+1]=++cnt,pos[cnt]=x[i]+1;
        }
    }
	
	memset(d,63,sizeof(d));
	for(int i=1;i<=n+1;i++) if(id[i]) bfs(i);
	memset(dp,63,sizeof(dp));dp[0]=0;

	for(int i=0;i<(1<<cnt);i++){
		if(dp[i]>=INF) continue;
		for(int j=1;j<=cnt;j++) for(int l=1;l<j;l++)
			if((~i>>j-1&1)&&(~i>>l-1&1))
				ckmin(dp[i|(1<<j-1)|(1<<l-1)],dp[i]+d[j][l]);
	} printf("%d\n",(dp[(1<<cnt)-1]>=INF)?-1:dp[(1<<cnt)-1]);
	return 0;
}