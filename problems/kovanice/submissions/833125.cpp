#include<bits/stdc++.h>
using namespace std;
//#define int long long only define int long long when necessarily for graphs

// idea: DSU + observation (if the number of elements strictly less than it = elements strictly more than it - 1 
// -> can define the position). build a DAG then DFS down: end at i (max number of smaller elements) start at i (max number of larger)

vector<int> sz, parent, visited;
vector<vector<int>> adj, rev;

// DSU + path compression + union by size
void make_set(int v){
	parent[v] = v;
	sz[v] = 1;
}

int find_set(int v){ // path compression
	if (v == parent[v]) return v;
	return parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b){ //union by size
	a = find_set(a), b = find_set(b);
	if (a != b){
		if (sz[a] < sz[b]) swap(a,b);
		parent[b] = a;
		sz[a] += sz[b];
	}
}

int main(){
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	int N,M,V;
	cin >> N >> M >> V;
	
	sz.resize(M+5);
	parent.resize(M+5);

	for (int i=1;i<=M;i++){
		make_set(i);
	}
	
	vector<pair<int,int>> order;
	
	while (V--){
		string s;
		cin >> s;
		for (int i=0;i<s.size();i++){
			if (s[i] == '='){
				int a = stoi(s.substr(0,i));//substr for slicing, stoi for convering string to integer
				int b = stoi(s.substr(i+1));
				union_sets(a,b);
				break;
			} else if (s[i] == '<'){
				int a = stoi(s.substr(0,i));
				int b = stoi(s.substr(i+1));
				order.push_back({a,b});
			}
		}
	}
	
	adj.resize(M+5);
	rev.resize(M+5);
	
	vector<int> point_to(M+5,0);
	vector<int> point_away(M+5,0);
	
	set<pair<int,int>> edges; //edges have to be unique for some reason
	for (const auto& x : order){
		int u = find_set(x.first);
		int v = find_set(x.second);
		if (u == v) continue;
		auto it = edges.find({u,v});
		if (it == edges.end()){
			adj[u].push_back(v);
			rev[v].push_back(u);
			point_to[v]+=1; //all nodes pointing toward i
			point_away[u]+=1; //all nodes pointing away from i
			edges.insert({u,v});
		}
	}
	
	
	queue<int> q1, q2;
	vector<int> dp_min(M+5,1), dp_max(M+5,1); //forced lighter/heavier coins (all coins NECESSARILY BE LIGHTER/HEAVIER)
	set<int> real; //only representatives are real nodes and process
	for(int i=1;i<=M;i++){
		real.insert(find_set(i));
	}
	
	auto it = real.begin();
	while (it != real.end()){
		if (point_to[*it] == 0){ //these nodes got no other nodes pointing to it -> need to be K1
			q1.push(*it);
		}
		if(point_away[*it] == 0){
			q2.push(*it);
		}
		it++;
	}
	
	while (!q1.empty()){
		int cur = q1.front();
		q1.pop();
		for(const auto& nb:adj[cur]){
			dp_min[nb] = max(dp_min[nb], dp_min[cur]+1); //calculate the MAXIMUM number of lighter coins
			point_to[nb]--; //just processed one toward -> delete 1 line pointing to
			if (point_to[nb] == 0){ //if no nodes pointing to nb -> process nb as it has to be the lightest coin possible now
				q1.push(nb);
			}
		}
	}
	
	while (!q2.empty()){
		int cur = q2.front();
		q2.pop();
		for(const auto& nb:rev[cur]){
			dp_max[nb] = max(dp_max[nb], dp_max[cur]+1); //calculate the MAXIMUM number of heavier coins
			point_away[nb]--; //just processed one toward -> delete 1 line pointing to
			if (point_away[nb] == 0){ //if no nodes pointing to nb -> process nb as it has to be the heaviest coin possible now
				q2.push(nb);
			}
		}
	}
	
	for (int i=1;i<=M;i++){
		int rep = find_set(i);
		if (dp_min[rep] + dp_max[rep] == N+1){ //if the number of lighter coins + heavier coins = N+1 -> can determine the pos
												// else cannot
			cout << "K" << dp_min[rep] << "\n";
		} else {
			cout << "?" << "\n";
		}
	}
	return 0;
}
