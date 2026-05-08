#include <bits/stdc++.h>
using namespace std;
#define int long long
std::vector <vector<int>> adj(1e5+5);
int cc;

vector<int> parent(1e5+5), rnk(1e5+5);

void make_set(int v) {
    parent[v] = v;
    rnk[v] = 0;
}

int find_set(int v) {
    if (v == parent[v])
        return v;
    return parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
		cc--;
        if (rnk[a] < rnk[b])
            swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b])
            rnk[a]++;
    }
}


int32_t main(){
	int n, m, q, zero=0, cnt=0;
	std::cin >> n >> m >> q;
	std::vector <pair<int, int>> one;
	cc=n;
	for(int i=0; i<n; i++) make_set(i);
	for(int i=0; i<q; i++){
		int a, b, c;
		std::cin >> a >> b >> c;
		if(c==0){
			adj[a].push_back(b);
			adj[b].push_back(a);
			union_sets(a, b);
			zero++;
		}
		else{
			one.push_back({a, b});
			cnt++;
		}
	}
	
	for(auto v:one){//only can if they in diff cc
		if(find_set(v.first)==find_set(v.second)){
			std::cout << "No\n";
			return 0;
		}
	}
	
	//dont add the 1's first check how many connected components if>=3 then can add 3 edges which are all 1's
	//dfs? and check how many connected component?  theres k connected components max number of edges must be 0's + (k(k-1)/2)
	if(m==n-1){
		if(cnt) std::cout << "No\n";
		else std::cout << "Yes\n";
	}
	else if(cc==3 && m==n) std::cout << "Yes\n";
	else if(m<=n-cc+cc*(cc-1)/2 && cc>=4) std::cout << "Yes\n";
	else std::cout << "No\n";
	
	
}
