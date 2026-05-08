#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,4>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

int n,m;
vector<int>adj[100005];
int sz[100005];
int d[100005];

void dfs(int index, int par){
	if((int)adj[index].size()>=2&&adj[index][0]==par) swap(adj[index][0],adj[index][1]);
	sz[index]=1;
	for(auto &it:adj[index]){
		if(it==par) continue;
		d[it]=d[index]+1;
		dfs(it,index);
		sz[index]+=sz[it];
		if(sz[adj[index][0]]<sz[it]) swap(adj[index][0],it);
	}
}

int pp[100005];
int hp[100005];
int in[100005];
int out[100005];
int ord[100005];
int pre[100005];
int ptr=0;

int two[22][100005];

void hld(int index, int par){
	in[index]=++ptr;
	ord[in[index]]=index;
	for(int x=0;x<19;x++){
		two[x+1][index]=two[x][two[x][index]];
	}
	for(auto it:adj[index]){
		if(it==par) continue;
		if(it==adj[index][0]){
			hp[it]=hp[index];
		}
		else hp[it]=it;
		pp[it]=index;
		two[0][it]=index;
		hld(it,index);
	}
	out[index]=ptr;
}

int lca(int a, int b){
	if(d[a]>d[b]) swap(a,b);
	int diff=d[b]-d[a];
	for(int x=0;x<19;x++){
		if(diff&(1<<x)) b=two[x][b];
	}
	if(a==b) return a;
	for(int x=19;x>=0;x--){
		if(two[x][a]!=two[x][b]){
			a=two[x][a];
			b=two[x][b];
		}
	}
	return two[0][a];
}

inline int combine(int a, int b){
	return max(a,b);
}

struct node{
	int s,e,m;
	node *l,*r;
	int v;
	int lazyUpd;
	
	node(int ss, int ee):s(ss),e(ee),m((s+e)>>1),v(0),lazyUpd(0){
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void self_add(int x){
		v+=x;
		lazyUpd+=x;
	}
	
	void forceProp(){
		if(s==e) return;
		if(lazyUpd){
			l->self_add(lazyUpd),r->self_add(lazyUpd);
			lazyUpd=0;
		}
	}
	
	void rangeUpd(int x, int y, int c){
		if(x<=s&&y>=e){
			self_add(c);
			return;
		}
		forceProp();
		if(x<=m) l->rangeUpd(x,y,c);
		if(y>m) r->rangeUpd(x,y,c);
		v=combine(l->v,r->v);
	}
	
	int query(int x, int y){
		if(x<=s&&y>=e){
			return v;
		}
		forceProp();
		if(y<=m) return l->query(x,y);
		if(x>m) return r->query(x,y);
		return combine(l->query(x,m),r->query(m+1,y));
	}
};

void solve(){
	cin >> n >> m;
	
	int temp,temp2;
	for(int x=0;x<n-1;x++){
		cin >> temp >> temp2;
		adj[temp].push_back(temp2);
		adj[temp2].push_back(temp);
	}	
	
	dfs(1,-1);
	hp[1]=1;
	hld(1,-1);
	
	node st(0,n+5);
	
	//initialise
	set<pii>se;
	for(int x=1;x<=n;x++){
		se.insert({x,x});
		st.rangeUpd(in[x],out[x],1);
		pre[x]=-1;
	}
	
	int temp3;
	for(int x=0;x<m;x++){
		cin >> temp;
		if(temp==1){
			//paint
			cin >> temp2;
			if(pre[temp2]!=-1){
				st.rangeUpd(in[pre[temp2]],out[pre[temp2]],1);
				pre[temp2]=-1;
			}
			int notake=-1;
			while(temp2!=0){
				//hp[temp2] to temp2
				
				//cakerun trick
				pii range={in[hp[temp2]],in[temp2]};
				while(1){
					auto it=se.lower_bound({range.first,range.first});
					if(it==se.end()) break;
					pii hold=*it;
					swap(hold.first,hold.second);
					if(hold.first>range.second) break;
					////dlt
					//int take=ord[hold.first];
					//st.rangeUpd(in[take],out[take],-1);
					//take=ord[hold.second];
					//if(pre[take]!=-1){
						//st.rangeUpd(in[pre[take]],out[pre[take]],1);
						//pre[take]=-1;
					//}
					//se.erase(se.find({hold.second,hold.first}));
					
					////insert
					//if(hold.second>range.second){
						//se.insert({hold.second,range.second+1});
						//int take=ord[range.second+1];
						//st.rangeUpd(in[take],out[take],1);
						//take=ord[hold.second];
						//if(pre[take]!=-1){
							//st.rangeUpd(in[pre[take]],out[pre[take]],1);
						//}
					//}
					
					if(hold.second>range.second){
						//partial
						int take=ord[hold.first];
						st.rangeUpd(in[take],out[take],-1);
						take=ord[range.second+1];
						st.rangeUpd(in[take],out[take],1);
						se.erase(se.find({hold.second,hold.first}));
						se.insert({hold.second,range.second+1});
					}
					else{
						int take=ord[hold.first];
						st.rangeUpd(in[take],out[take],-1);
						//cout << in[take] << " " << out[take] << " minus\n";
						take=ord[hold.second];
						//cout << pre[take] << " " << notake
						if(pre[take]!=-1&&pre[take]!=notake){
							st.rangeUpd(in[pre[take]],out[pre[take]],1);
							//cout << "trigger\n";
							pre[take]=-1;
						}
						se.erase(se.find({hold.second,hold.first}));
					}
				}
				
				se.insert({range.second,range.first});
				int take=hp[temp2];
				st.rangeUpd(in[take],out[take],1);	
				if(pp[take]!=0&&pre[pp[take]]!=take){
					if(pre[pp[take]]!=-1){
						//cout << "trigger3\n";
						int hold=pre[pp[take]];
						st.rangeUpd(in[hold],out[hold],1);
					}
					st.rangeUpd(in[take],out[take],-1);
					//cout << "trigger2\n";
					pre[pp[take]]=take;
				}
				notake=hp[temp2];
				temp2=pp[hp[temp2]];
			}
		}
		else if(temp==2){
			//path query
			cin >> temp2 >> temp3;
			int hold=lca(temp2,temp3);
			cout << st.query(in[temp2],in[temp2])+st.query(in[temp3],in[temp3])-2*st.query(in[hold],in[hold])+1 << "\n";
		}
		else{
			//subtree query
			cin >> temp2;
			int hold=st.query(in[temp2],out[temp2]);
			cout << hold << "\n";
		}
	}
	
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
