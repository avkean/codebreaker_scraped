#include <bits/stdc++.h>
using namespace std;

#define int long long

#define MAX 300007
pair<int, int> par[MAX];
int stsz[MAX];

pair<int, int> root(int x){
	if (par[x].first == x) return {x, 0};
	
	pair<int, int> res = root(par[x].first);
	
	if (par[x].second){
		return {res.first, (1 - res.second)};
	}
	else return res;
}

void merge(int a, int b){

	pair<int, int> resa = root(a), resb = root(b);
	
	//x, y to be diff
	//x + even, y to be diff
	//x + even, y + even, to be diff
	
	
	if (stsz[resa.first] < stsz[resb.first]){
		par[resa.first] = {resb.first, (resa.second + resb.second + 1)%2};
		stsz[resb.first] += stsz[resa.first];
	}
	else{
		par[resb.first] = {resa.first, (resa.second + resb.second + 1)%2};
		stsz[resa.first] += stsz[resb.first];
	}
}

main(){
	int n, m; cin >> n >> m;

	for (int x = 0; x <= n; x++) par[x] = {x, 0}, stsz[x] = 1;

	for (int x = 0; x < m; x++){
		int a, b; cin >> a >> b;
		
		pair<int, int> resa = root(a), resb = root(b);
		
		if (resa.first != resb.first){
			merge(a, b);
		}
		else{
			if (resa.second == resb.second){
				cout << x+1; break;
			}
		}
	}
	
}
