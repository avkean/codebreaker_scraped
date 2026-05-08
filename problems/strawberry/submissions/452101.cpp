#include <bits/stdc++.h>
using namespace std;
#define int long long
struct line{
	long long m,c;
	line(): m(0),c(4e18){}
	line(long long M, long long C): m(M),c(C){}
	int operator()(long long x){return m*x+c;}
	bool operator==(line y){return m==y.m&&c==y.c;}
};
struct node{
	int s,e,m;
	line sth;
	node *l,*r;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		sth=line();
		l=r=nullptr;
	}
	void create(){
		if(l!=nullptr) return;
		l=new node(s,m);
		r=new node(m,e);
	}
	void update(line nl){
		bool ls=nl(s)<sth(s),mid=nl(m)<sth(m),rs=nl(e)<sth(e);
		if(mid) swap(nl,sth);
		if(e-s==1||nl==line()||ls==rs) return;
		create();
		if(ls!=mid) l->update(nl);
		else if(rs!=mid) r->update(nl);
		else return;
	}
	int query(int x){
		if(e-s==1||l==nullptr) return sth(x);
		if(x<m) return min(sth(x),l->query(x));
		else return min(sth(x),r->query(x));
	}
} *root[1505];
int32_t main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,q;
    cin >> n >> q;
    long long p[n],v[n];
    for(int i=0; i<n-1; i++) cin >> p[i] >> v[i];
    cin >> p[n-1];
    for(int i=0; i<=n; i++) root[i]=new node(0,1e9+5);
    root[1]->update(line(v[0],-v[0]*p[0]));
    long long dp[n+5][n+5];
    dp[0][1]=0;
    for(int i=1; i<n-1; i++){
		for(int j=i+1; j>=1; j--){
			dp[i][j]=root[j-1]->query(p[i]);
			if(dp[i][j]<5e18) root[j]->update(line(v[i],dp[i][j]-v[i]*p[i]));
		}
	}
	for(int j=1; j<n; j++) dp[n-1][j]=root[j]->query(p[n-1]);
	vector<pair<long long,int> > mono[n+5];
	for(int i=1; i<n; i++){
		for(int j=i; j<n; j+=i){
			if(mono[i].empty()||mono[i].back().first>dp[n-1][j]){
				if(dp[n-1][j]<5e18) mono[i].push_back({dp[n-1][j],j});
			}
		}
	}/*
	long long nai[1505][1505];
	int prev[1505][1505];
	memset(prev,-1,sizeof(prev));
	memset(nai,-1,sizeof(nai));
	nai[0][1]=0;
	for(int i=1; i<n-1; i++){
		for(int j=2; j<=i+1; j++){
			for(int k=0; k<i; k++){
				if(nai[k][j-1]==-1) continue;
				if(nai[i][j]==-1) nai[i][j]=nai[k][j-1]+v[k]*(p[i]-p[k]),prev[i][j]=k;
				else if(nai[i][j]>nai[k][j-1]+v[k]*(p[i]-p[k])){
					nai[i][j]=nai[k][j-1]+v[k]*(p[i]-p[k]);
					prev[i][j]=k;
				}
			}
		}
	}
	for(int i=0; i<n-1; i++){
		for(int j=1; j<n; j++){
			if(nai[i][j]==-1) continue;
			if(nai[n-1][j]==-1) nai[n-1][j]=nai[i][j]+v[i]*(p[n-1]-p[i]),prev[n-1][j]=i;
			else if(nai[n-1][j]>nai[i][j]+v[i]*(p[n-1]-p[i])){
				nai[n-1][j]=nai[i][j]+v[i]*(p[n-1]-p[i]);
				prev[n-1][j]=i;
			}
		}
	}*/
	
	for(int i=0; i<q; i++){
		long long a,b;
		cin >> a >> b;
		if(a>=n||mono[a].empty()||mono[a].back().first>b){
			cout << -1 << '\n';
			continue;
		}
		int lo=0,hi=mono[a].size()-1,mid;
		while(lo<hi){
			mid=(lo+hi)/2;
			if(mono[a][mid].first>b) lo=mid+1;
			else hi=mid;
		}
		cout << mono[a][lo].second << '\n';
	}
}