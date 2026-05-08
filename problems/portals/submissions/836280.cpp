#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

struct edge{
	LL cost;
	LL v1,v2;
};

const LL MAXN=1e5+5;
PLL temp[2*MAXN];
vector<edge> road;

bool chk(edge e1, edge e2){
	return e1.cost<e2.cost;
}

class DisjointSets {
  private:
	vector<LL> parents;
	vector<LL> sizes;

  public:
	DisjointSets(LL size) : parents(size), sizes(size, 1) {
		for (int i = 0; i < size; i++) { parents[i] = i; }
	}

	int find(int x) { return parents[x] == x ? x : (parents[x] = find(parents[x])); }

	bool unite(int x, int y) {
		int x_root = find(x);
		int y_root = find(y);
		if (x_root == y_root) { return false; }

		if (sizes[x_root] < sizes[y_root]) { std::swap(x_root, y_root); }
		sizes[x_root] += sizes[y_root];
		parents[y_root] = x_root;
		return true;
	}

	bool connected(int x, int y) { return find(x) == find(y); }
};

signed main(){
	FAST;
	LL n; cin>>n;
	
	FR(i,1,n+1){
		LL c; cin>>c;
		FOR(j,2){
			LL p; cin>>p;
			if (temp[p].A==0) temp[p].A=i;
			else temp[p].B=i;
		}
		FOR(j,2){
			LL p; cin>>p;
			if (temp[p].A==0) temp[p].A=i+n;
			else temp[p].B=i+n;
		}
		
		edge ok;
		ok.cost=c;
		ok.v1=i;
		ok.v2=i+n;
		road.push_back(ok);
	}
	FR(i,1,2*n+1){
		edge kk;
		kk.cost=0;
		kk.v1=temp[i].A;
		kk.v2=temp[i].B;
		road.push_back(kk);
	}
	
	sort(road.begin(), road.end(), chk);
	
	DisjointSets nodes(2*n+1);
	LL min_cost=0;
	LL added=0;
	for (edge &r : road) {
		LL status = nodes.unite(r.v1, r.v2);
		min_cost += status * r.cost;
		added += status;
	}
	cout<<min_cost;
	return 0;
}