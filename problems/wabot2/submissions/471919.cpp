#include <bits/stdc++.h>
using namespace std;
int n,m;
vector<int> adj[2000005];
vector<int> anc;
int pt;
pair<int,int> ans={1e8,1e8};
void dfs(int x){
	anc.push_back(x);
	int opt=pt;
		if(x<=n){
		while(pt<(int)anc.size()&&anc[pt]>=x+n){
			pt++;
		}
		ans=min(ans,make_pair((int)anc.size()-pt,x));
	}
	for(int i:adj[x]) dfs(i);
	pt=opt;
	anc.pop_back();
}
int32_t main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    long long val[m];
    mt19937_64 rng(177013);
    for(int i=0; i<m; i++) val[i]=rng();
    pair<int,int> arr[m];
    for(int i=0; i<m; i++) cin >> arr[i].first >> arr[i].second;
    sort(arr,arr+m);
    long long tag[2*n+5],ct=0,stop[n+2];
    int cnt=0;
    memset(stop,0,sizeof(stop));
    for(int i=1; i<=n; i++){
		ct^=stop[i];
		while(cnt<m&&arr[cnt].first<=i){
			ct^=val[cnt];
			stop[arr[cnt].second+1]^=val[cnt];
			cnt++;
		}
		tag[i]=ct;
	}
	for(int i=n+1; i<=2*n; i++) tag[i]=tag[i-n];
	unordered_map<long long,int> prev;
	vector<pair<int,int> > yo;
	for(int i=2*n; i>0; i--){
		if(prev.find(tag[i])!=prev.end()){
			yo.push_back({i,prev[tag[i]]-1});
		}
		prev[tag[i]]=i;
	}
	reverse(yo.begin(),yo.end());
	vector<pair<int,int> > cons;
	int par=2*n+1;
	int p[2*n+5];
	for(int i=2*n; i>0; i--){
		while(!yo.empty()&&yo.back().first>i){
			par=min(par,yo.back().second);
			yo.pop_back();
		}
		p[i]=par;
		adj[par].push_back(i);
	}
	dfs(2*n+1);
	vector<int> nah;
	if(ans.first==1){
		cout << 0;
		return 0;
	}
	cout << (ans.first+1)/2 << '\n';
	int ok=ans.second;
	while(ok<ans.second+n){
		nah.push_back(ok);
		ok=p[ok];
	}
	sort(nah.begin(),nah.end());
	for(int i=0; i<(int)nah.size()/2; i++){
		cout << nah[i]+1 << ' ' << nah[i+(nah.size()+1)/2] << '\n';
	}
	if(ans.first%2==1){
		cout << nah[nah.size()/2]+1 << ' ' << nah[nah.size()/2+1] << '\n';
	}
}
