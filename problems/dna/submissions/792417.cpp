#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
int m, k, r;
vector<int> v; 
int mem[50005][4][11];
int dp(int i, int p, int a){
	if(a > k)return 0;
	if(i >= m)return mem[i][p][a]=1;
	if(mem[i][p][a] != -1)return mem[i][p][a];
	int res=0;
	for(int c=0;c<4;c++){
		if(v[i]!=-1 and v[i]!=c)continue;
		res+=dp(i+1, c, a+(c<p));
	}
	//printf("dp i %lld, p %lld, a %lld : res %lld\n", i, p, a, res);
	return mem[i][p][a] = res;
}
signed main(){
	cin>>m>>k>>r;
	v.resize(m);
	string s;
	cin>>s;
	for(int i=0;i<m;i++){
		if(s[i]=='N')v[i]=-1;
		else if(s[i]=='A')v[i]=0;
		else if(s[i]=='C')v[i]=1;
		else if(s[i]=='G')v[i]=2;
		else v[i]=3;
	}
	memset(mem, -1, sizeof mem);
	dp(0, 0, 1);
	vector<int> ans(m, -1);
	int a=1;
	for(int i=0;i<m;i++){
		int sm=0;
		//printf("determining %lld need %lldth\n", i, r);
		for(int c=0;c<4;c++){
			int cont=max(0ll, mem[i+1][c][a+(c<(i==0?0:ans[i-1]))]);
			sm+=cont;
			//printf("put %lld, prefix %lld\n", c, sm);
			if(sm >= r){
				ans[i]=c;
				r-=(sm-cont);
				break;
			}
		}
		if(i != 0 and ans[i] < ans[i-1])a++;
		assert(ans[i] != -1);
	}
	for(int i=0;i<m;i++){
		if(ans[i]==0)cout<<'A';
		else if(ans[i]==1)cout<<'C';
		else if(ans[i]==2)cout<<'G';
		else cout<<'T';
	}
}
