#include <bits/stdc++.h>
using namespace std;
#define buc 500
#define ibuc 550
struct pair_hash {
    size_t operator()(pair<uint64_t,uint64_t> x) const {
        return (x.first<<20ll)+x.second;
    }
};
int dx[]={1,0,-1,0},dy[]={0,1,0,-1};
int n,m;
basic_string<int> adj[200005];
unordered_set<pair<int,int>,pair_hash > eds;
int par[200005],col[200005],bigind[200005],mat[ibuc][ibuc];
vector<int> bigs;
unordered_map<int,basic_string<int> > bignei[ibuc];
int find(int x){
	if(par[x]==x) return x;
	return par[x]=find(par[x]);
}
void merge(int x, int y){
	x=find(x); y=find(y);
	if(x==y) return;
	assert(!(bigind[x]&&!bigind[y]));
	par[x]=y;
	assert(col[x]==col[y]);
	col[x]=col[y];
	if(bigind[y]&&!bigind[x]){
		int by=bigind[y];
		for(int i:adj[x]){
			int z=find(i);
			if(z==y) continue;
			bignei[by][col[z]].push_back(z);
			if(bigind[z]) mat[by][bigind[z]]=1,mat[bigind[z]][by]=1;
		}
	}
	if(!bigind[y]){
		if(adj[x].size()>adj[y].size()) swap(adj[x],adj[y]);
		for(int i:adj[x]) adj[y].push_back(i);
	}
	adj[x].clear();
	if(bigind[x]&&bigind[y]){
		int bx=bigind[x],by=bigind[y];
		for(auto [i,us]:bignei[bx]){
			for(int j:us){
				if(col[find(j)]!=i) continue;
				bignei[by][i].push_back(j);
			}
		}
		bignei[bx].clear();
		for(int i=0; i<ibuc; i++){
			if(mat[bx][i]){
				mat[by][i]=1;
				mat[i][by]=1;
			}
		}
	}
}
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for(int i=0; i<200005; i++) par[i]=i;
    cin >> n >> m;
    int arr[n][m],lab[n][m];
    memset(lab,-1,sizeof(lab));
    for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			cin >> arr[i][j];
		}
	}
	int cur=1;
	vector<pair<int,int> > st;
	for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			if(lab[i][j]!=-1) continue;
			st.push_back({i,j});
			while(!st.empty()){
				pair<int,int> x=st.back();
				st.pop_back();
				if(lab[x.first][x.second]!=-1) continue;
				lab[x.first][x.second]=cur;
				for(int k=0; k<4; k++){
					int nx=x.first+dx[k],ny=x.second+dy[k];
					if(nx<0||nx>=n||ny<0||ny>=m) continue;
					if(arr[nx][ny]==arr[x.first][x.second]) st.push_back({nx,ny});
				}
			}
			col[cur]=arr[i][j];
			cur++;
		}
	}
	for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			int a,b;
			if(i<n-1&&lab[i][j]!=lab[i+1][j]){
				a=lab[i][j],b=lab[i+1][j];
				if(a>b) swap(a,b);
				if(eds.find({a,b})==eds.end()){
					adj[a].push_back(b);
					adj[b].push_back(a);
					eds.insert({a,b});
				}
			}
			if(j<m-1&&lab[i][j]!=lab[i][j+1]){
				a=lab[i][j],b=lab[i][j+1];
				if(a>b) swap(a,b);
				if(eds.find({a,b})==eds.end()){
					adj[a].push_back(b);
					adj[b].push_back(a);
					eds.insert({a,b});
				}
			}
		}
	}
	bigs.push_back(-1);
	for(int i=1; i<cur; i++){
		if((int)adj[i].size()>=buc){
			bigind[i]=bigs.size();
			bigs.push_back(i);
			for(int j:adj[i]){
				bignei[bigind[i]][col[j]].push_back(j);
				if(!bigind[j]) continue;
				mat[bigind[i]][bigind[j]]=1;
				mat[bigind[j]][bigind[i]]=1;
			}
		}
	}
	
	int q;
	cin >> q;
	vector<int> tomerge;
	while(q--){
		int a,b,c;
		cin >> a >> b >> c;
		a--; b--;
		tomerge.clear();
		int x=find(lab[a][b]);
		col[x]=c;
		if(bigind[x]){
			int xb=bigind[x];
			for(int j:bignei[xb][c]){
				int y=find(j);
				if(col[y]!=c||x==y) continue;
				tomerge.push_back(y);
			}
			bignei[xb].erase(c);
			for(int i:tomerge) merge(i,x);
			x=find(x);
			xb=bigind[x];
			for(int j=1; j<(int)bigs.size(); j++){
				int y=find(bigs[j]),yb=bigind[y];
				if(mat[xb][yb]&&x!=y){
					bignei[yb][c].push_back(x);
				}
			}
		}
		else{
			for(int j:adj[x]){
				int y=find(j);
				if(x==y) continue;
				if(col[y]!=c&&bigind[y]){
					bignei[bigind[y]][c].push_back(x);
				}
				if(col[y]!=c) continue;
				tomerge.push_back(y);
			}
			for(int i:tomerge){
				if(bigind[x]) merge(i,x);
				else merge(x,i);
				x=find(x);
				if(!bigind[x]&&(int)adj[x].size()>=buc){
					bigind[x]=bigs.size();
					bigs.push_back(x);
					for(int j:adj[x]){
						int y=find(j);
						if(x==y) continue;
						bignei[bigind[x]][col[y]].push_back(y);
						if(!bigind[y]) continue;
						mat[bigind[x]][bigind[y]]=1;
						mat[bigind[y]][bigind[x]]=1;
					}
					adj[x].clear();
				}
			}
			
		}
	}
	for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			cout << col[find(lab[i][j])];
			if(j<m-1) cout << ' ';
		}
		cout << '\n';
	}
}
