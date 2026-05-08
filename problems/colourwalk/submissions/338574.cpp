#include <bits/stdc++.h>
using namespace std;
bool got(vector<pair<pair<int,int>,int> > &v, pair<int,int> &yay){
	for(auto i:v){
		if(i.first==yay) return true;
	}
	return false;
}
int dist(pair<int,int> a, pair<int,int> b, pair<int,int> c){
	int ret=6;
	if(b.first==a.first||b.first==a.second) ret--;
	if(b.second==a.first||b.second==a.second) ret--;
	if(c.first==a.first||c.first==a.second||c.first==b.first||c.first==b.second) ret--;
	if(c.second==a.first||c.second==a.second||c.second==b.first||c.second==b.second) ret--;
	return ret;
}
int32_t main(){
    ios_base::sync_with_stdio(0); 
    cin.tie(0); 
    int n,e,bruh;
    cin >> n >> e >> bruh;
    if(bruh==2){
		int arr[n+1];
		for(int i=0; i<n; i++) cin >> arr[i+1];
		for(int i=0; i<e; i++){
			int a,b;
			cin >> a >> b;
			if(arr[a]!=arr[b]){
				cout << 1;
				return 0;
			}
		}
		cout << -1;
		return 0;
	}
	else if(bruh==3){
		int arr[n+1];
		long long tag[n+1];
		memset(tag,0,sizeof(tag));
		for(int i=0; i<n; i++) cin >> arr[i+1];
		vector<int> adj[n+1];
		vector<pair<int,int> > edge;
		for(int i=0; i<e; i++){
			int a,b;
			cin >> a >> b;
			adj[a].push_back(b);
			adj[b].push_back(a);
			edge.push_back({a,b});
			if(arr[a]!=arr[b]){
				long long hash=min(arr[a],arr[b])*1000000+max(arr[a],arr[b]);
				if(tag[a]!=0&&tag[a]!=hash){
					cout <<2;
					return 0;
				}
				if(tag[b]!=0&&tag[b]!=hash){
					cout <<2;
					return 0;
				}
				tag[a]=tag[b]=hash;
			}
		}
		queue<pair<int,int> > q;
		int v[n+1],path[n+1];
		memset(v,0,sizeof(v));
		memset(path,0,sizeof(path));
		for(int i=1; i<=n; i++){
			if(tag[i]!=0){
				
				q.push({i,0});
				v[i]=1;
			}
		}
		while(!q.empty()){
			int a=q.front().first,b=q.front().second;
			q.pop();
			for(int i:adj[a]){
				if(v[i]) continue;
				path[i]=b+1;
				v[i]=1;
				tag[i]=tag[a];
				q.push({i,b+1});
			}
		}
		int ans=INT_MAX;
		for(int i=0; i<e; i++){
			int a=edge[i].first,b=edge[i].second;
			if(tag[a]!=tag[b]) ans=min(ans,path[a]+path[b]+3);
		}
			
		if(ans!=INT_MAX) cout << ans;
		else cout << -1;
		return 0;
	}
    int col[n+1];
    for(int i=1; i<=n; i++) cin >> col[i];
    vector<int> adj[n+1];
    for(int i=0; i<e; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	vector<pair<pair<int,int>,int> > near[n+1];
	queue<pair<pair<int,int>,pair<int,int> > > q;
	for(int i=1; i<=n; i++){
		for(int j:adj[i]){
			if(col[i]!=col[j]){
				pair<int,int> yay={min(col[i],col[j]),max(col[i],col[j])};
				q.push({{i,1},yay});
				q.push({{j,1},yay});
			}
		}
	}
	while(!q.empty()){
		pair<int,int> x=q.front().first,yay=q.front().second;
		q.pop();
		if(near[x.first].size()>=4||got(near[x.first],yay)){
			continue;
		}
		near[x.first].push_back({yay,x.second});
		for(int j:adj[x.first]){
			if(near[j].size()<4&&!got(near[j],yay)){
				q.push({{j,x.second+1},yay});
			}
		}
	}
	int ans=1e8;
	for(int i=1; i<=n; i++){
		for(int j:adj[i]){
			if(col[i]==col[j]) continue;
			for(auto a:near[i]){
				for(auto b:near[j]){
					if(dist({col[i],col[j]},a.first,b.first)>=4){
						ans=min(ans,a.second+b.second+1);
					}
				}
			}
		}
	}
	cout << (ans==(int)1e8?-1:ans);
}
