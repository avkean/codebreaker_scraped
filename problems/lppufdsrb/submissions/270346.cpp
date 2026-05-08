#include <bits/stdc++.h>
using namespace std;
int par[200005],sz[200005];
int find(int x){
	if(par[x]==x) return x;
	return par[x]=find(par[x]);
}
void merge(int x, int y){
	x=find(x); y=find(y);
	if(x==y) return;
	sz[y]+=sz[x];
	sz[x]=0;
	par[x]=y;
}
int par2[200005],sz2[200005];
int find2(int x){
	if(par2[x]==x) return x;
	return par2[x]=find2(par2[x]);
}
void merge2(int x, int y){
	x=find2(x); y=find2(y);
	if(x==y) return;
	sz2[y]+=sz2[x];
	sz2[x]=0;
	par2[x]=y;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,m,q;
	cin >> n >> m;
	for(int i=0; i<=n; i++){
		par[i]=i;
		sz[i]=1;
	}
	pair<int,int> v[m];
	for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		v[i]={a,b};
	}
	cin >> q;
	vector<pair<pair<int,int>,pair<pair<int,int>,int> > > qu;
	int ans[q],buck=350;
	for(int i=0; i<q; i++){
		int a,b,c;
		cin >> c >> a >> b;
		if(b-a+1<=buck+10){
			for(int j=a; j<=b; j++){
				merge(v[j].first,v[j].second);
			}
			ans[i]=sz[find(c)];
			for(int j=a; j<=b; j++){
				par[v[j].first]=v[j].first;
				par[v[j].second]=v[j].second;
				sz[v[j].first]=sz[v[j].second]=1;
			}
		}
		else qu.push_back({{a/buck,b},{{i,a},c}});
	}
	sort(qu.begin(),qu.end());
	int c1=0,c2=0,prev=-1;
	for(int i=0; i<(int)qu.size(); i++){
		if(qu[i].first.first!=prev){
			prev=qu[i].first.first;
			for(int j=0; j<=n; j++){
				par[j]=j;
				par2[j]=-1;
				sz[j]=1;
				sz2[j]=0;
			}
			c1=c2=(prev+1)*buck;
		}
		
		while(c2<=qu[i].first.second){
			merge(v[c2].first,v[c2].second);
			c2++;
		}
		stack<pair<int,int> > undo;
		while(c1>qu[i].second.first.second){
			c1--;
			int p1=find(v[c1].first),p2=find(v[c1].second);
			if(p1==p2) continue;
			if(par2[p1]==-1){
				par2[p1]=p1;
				sz2[p1]=sz[p1];
			}
			if(par2[p2]==-1){
				par2[p2]=p2;
				sz2[p2]=sz[p2];
			}
			merge2(p1,p2);
			undo.push({p1,p2});
		}
		int p=find(qu[i].second.second);
		if(par2[p]==-1) ans[qu[i].second.first.first]=sz[p];
		else ans[qu[i].second.first.first]=sz2[find2(p)];
		while(!undo.empty()){
			int p1=undo.top().first,p2=undo.top().second;
			undo.pop();
			par2[p1]=-1;
			par2[p2]=-1;
			sz2[p1]=0;
			sz2[p2]=0;
		}
		c1=(prev+1)*buck;
	}
	for(int i=0; i<q; i++) cout << ans[i] << '\n';
}
/*5 6
0 1
1 2
2 3
3 4
0 3
0 4
5
0 0 5
0 0 3
0 4 5
2 2 3
0 2 3*/
