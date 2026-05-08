#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100005];
int st[100005],en[100005],v[100005];
bool can=false;
void dfs(int x){
	v[x]=1;
	if(en[x]) can=true;
	for(int i:adj[x]) if(!v[i]) dfs(i);
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,r,c;
    cin >> n >> r >> c;
    int arr[n][4];
    vector<int> disc;
    disc.push_back(1);
    disc.push_back(r);
    disc.push_back(c);
    for(int i=0; i<n; i++){
		for(int j=0; j<4; j++){
			cin >> arr[i][j];
			disc.push_back(arr[i][j]);
		}
		disc.push_back(arr[i][0]-1);
		disc.push_back(arr[i][1]-1);
		disc.push_back(arr[i][2]+1);
		disc.push_back(arr[i][3]+1);
	}
	sort(disc.begin(),disc.end());
	unordered_map<int,int> mp;
	int cnt=1;
	for(int i=0; i<(int)disc.size(); i++){
		if(i&&disc[i]==disc[i-1]) continue;
		mp[disc[i]]=cnt;
		cnt++;
	}
	r=mp[r]; c=mp[c];
	for(int i=0; i<n; i++){
		for(int j=0; j<4; j++) arr[i][j]=mp[arr[i][j]];
	}
	set<pair<pair<int,int>,int> > s[4][1000000];
	set<pair<pair<int,int>,int> >::iterator it;
	for(int i=0; i<n; i++){
		it=s[2][arr[i][0]-1].lower_bound({{arr[i][1],0},0});
		if(it!=s[2][arr[i][0]-1].begin()) it--;
		for(; it!=s[2][arr[i][0]-1].end(); it++){
			if(it->first.second<arr[i][1]) continue;
			if(it->first.first>arr[i][3]) break;
			adj[it->second].push_back(i);
			adj[i].push_back(it->second);
		}
		it=s[3][arr[i][1]-1].lower_bound({{arr[i][0],0},0});
		if(it!=s[3][arr[i][1]-1].begin()) it--;
		for(; it!=s[3][arr[i][1]-1].end(); it++){
			if(it->first.second<arr[i][0]) continue;
			if(it->first.first>arr[i][2]) break;
			adj[it->second].push_back(i);
			adj[i].push_back(it->second);
		}
		it=s[0][arr[i][2]+1].lower_bound({{arr[i][1],0},0});
		if(it!=s[0][arr[i][2]+1].begin()) it--;
		for(; it!=s[0][arr[i][2]+1].end(); it++){
			if(it->first.second<arr[i][1]) continue;
			if(it->first.first>arr[i][3]) break;
			adj[it->second].push_back(i);
			adj[i].push_back(it->second);
		}
		it=s[1][arr[i][3]+1].lower_bound({{arr[i][0],0},0});
		if(it!=s[1][arr[i][3]+1].begin()) it--;
		for(; it!=s[1][arr[i][3]+1].end(); it++){
			if(it->first.second<arr[i][0]) continue;
			if(it->first.first>arr[i][2]) break;
			adj[it->second].push_back(i);
			adj[i].push_back(it->second);
		}
		s[0][arr[i][0]].insert({{arr[i][1],arr[i][3]},i});
		s[1][arr[i][1]].insert({{arr[i][0],arr[i][2]},i});
		s[2][arr[i][2]].insert({{arr[i][1],arr[i][3]},i});
		s[3][arr[i][3]].insert({{arr[i][0],arr[i][2]},i});
		if(arr[i][0]==mp[1]) st[i]=1;
		if(arr[i][2]==r) en[i]=1;
	}
	for(int i=0; i<n; i++) if(!v[i]&&st[i]) dfs(i);
	if(can) cout << "No";
	else cout << "Yes";
    return 0;
}
/*8 12 16
10 13 12 14
7 4 9 13
3 14 8 15
5 3 11 3
1 8 5 9
1 11 2 14
6 4 6 7
2 2 3 7*/
