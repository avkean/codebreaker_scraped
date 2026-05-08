#include <bits/stdc++.h>
#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define pb push_back
#define ld long double
#define pll pair<int, int>
#define iii tuple<int,int,int>
#define int long long 
const int mod=1e9+7;

struct node {
       int s, e, m, lz;
	   pll v;
       node *l, *r;
       node (int S, int E){
              s=S, e=E, m=(s+e)/2, v={0, s}, lz=0;
              if(s!=e){
                     l=new node(s, m);
                     r=new node(m+1, e);
              }
       }
       void prop(){
              if(s==e or lz==0)return;
              l->v.f+=lz, r->v.f+=lz, l->lz+=lz, r->lz+=lz;
              lz=0;
       }
       pll combine(pll a, pll b){
		   if(a.f == b.f)return min(a, b);
		   return max(a, b);
       }
       void upd(int S, int E, int V){ // range add. 
              if((S==s and E==e) or s==e){
                     v.f+=V;
                     lz+=V;
                     return;
              }
              prop();
              if (E<=m) l->upd(S,E,V);
              else if (S>m) r->upd(S,E,V);
              else l->upd(S,m,V),r->upd(m+1,E,V);
              v=combine(l->v,r->v);
       }
       pll qry(int S,int E){
              if((S==s and E==e) or s==e){
                     return v;
              }
              prop();
              if(E<=m)return l->qry(S,E);
              if(S>m)return r->qry(S,E);
              return combine(l->qry(S,m),r->qry(m+1,E));
       }
} *root;


signed main(){
	int n,m;cin>>n>>m;
	vector<pair<int,int>> v(n+1, {0, 0});
	
	for(int i=1;i<=n;i++){
		cin>>v[i].f>>v[i].s;
	}
	v[0].s=1e9;
	vector<vector<int>> st(m+1);
	vector<int> prv(m+1, 0);
	for(int i=0;i<=m;i++){
		st[i].pb(0);
	}
	set<int> s;
	vector<pair<int,int>> dp(n+1, {0, 0});
	root = new node(0, n);
	for(int i=1;i<=n;i++){
		auto [col, val]=v[i];
		while(v[st[col][st[col].size()-1]].s < val){
			int l=st[col].size();
			//printf("minusing from %lld to %lld\n", st[col][l-2], st[col][l-1]-1);
			root->upd(st[col][l-2], st[col][l-1]-1, -v[st[col][l-1]].s);
			st[col].pop_back();
		}
		
		root->upd(st[col].back(), i-1, val);
		st[col].pb(i);
		s.erase(prv[col]);
		s.insert(i);
		prv[col]=i;
		if(s.size() != m){}
		else {
			//printf("querying from 0 to %lld\n", *s.begin()-1);
			pair<int,int> res=root->qry(0, *s.begin()-1);
			dp[i]=res;
			root->upd(i, i, res.f);
		}
		/*printf("i %lld, dp %lld, from %lld\n", i, dp[i].f, dp[i].s);
		for(int j=0;j<=n;j++){
			auto [a, b]=root->qry(j, j);
			printf("(%lld, %lld) ", a,b);
		}
		cout<<endl<<endl;*/
	}
	vector<bool> in(n+1, 0);
	int cur=n;
	while (cur > 0){
		map<int,pair<int,int>> mp;
		for(int i=dp[cur].s+1;i<=cur;i++){
			mp[v[i].f]=max(mp[v[i].f], {v[i].s, i});
		}
		if(mp.size() != m)continue;
		for(int i=dp[cur].s+1;i<=cur;i++){
			if(i==mp[v[i].f].s)in[i]=true;
		}
		cur = dp[cur].s;
		//cout<<cur<<endl;
	}
	for(int i=1;i<=n;i++){
		if(in[i])cout<<'O';
		else cout<<'X';
	}
}
