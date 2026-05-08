#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=5005;
const int INF=1<<30;

int dp[MAX][2][2],prv[MAX][2][2];

int K,N,M,A,B;
int V[MAX],S[MAX],T[MAX];

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>K>>N>>M>>A>>B;
	for (int i=0;i<K;i++) cin>>V[i];
	for (int i=0;i<N;i++) cin>>S[i],S[i]--;
	for (int i=0;i<M;i++) cin>>T[i],T[i]--;
	int ans=-INF;
	for (int i=N;i>=0;i--){
		for (int j=M;j>=0;j--) for (int a=0;a<2;a++) for (int b=0;b<2;b++){
			int v=-INF;
			if (j==M) v=max(v,0);
			if (a==0){
				if (i<N) v=max(v,prv[j][a][b]+B);
			}else v=max(v,dp[j][0][b]+A);
			if (b==0){
				if (j<M) v=max(v,dp[j+1][a][b]+B);
			}else v=max(v,dp[j][a][0]+A);
			if (i<N&&j<M&&S[i]==T[j]) v=max(v,prv[j+1][1][1]+V[S[i]]);
			dp[j][a][b]=v;
		}
		ans=max(ans,dp[0][1][1]);
		swap(dp,prv);
	}
	cout<<ans<<'\n';
}
