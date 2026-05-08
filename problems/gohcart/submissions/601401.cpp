//#include "artswap.h"
#include <bits/stdc++.h>
#include <cmath>
#include <algorithm>
#include <unistd.h>     //required for usleep()
#include <numeric>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef tuple<ll,ll,ll> tll;

mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count()); //call using rng()

const ll MOD =  998244353, HSH = 81446927, SS = 350; //350
const ll is_query = -(1LL<<62);

struct line{
    ll m,c;
    line(){
        m=0,c=1e10;
    }
    line(ll _m, ll _c){
        m=_m;
        c=_c;
    }
    ll operator ()(ll x){
        return m*x+c;
    }
};
struct node{
    ll s,e,m;
    line val;
    node *l,*r;
    node(ll _s, ll _e){
        s=_s;
        e=_e;
        m=(s+e)>>1;
        l= nullptr,r= nullptr;
    }
    void create(){
        l=new node(s,m);
        r=new node(m+1,e);
    }
    void upd(line a){
        if (a(s)<val(s)) swap(a,val); //keep the first s first
        if (val(e)<a(e)) return; //line wins everytime
        //val(s)>=a(s) always
        if (s==e) return;
        if (l==nullptr){
            create();
        }
        if (val(m)<a(m)){
            r->upd(a);
        } else{
            swap(a,val);
            l->upd(a);
        }
    }
    ll query(ll p){
        if (s==e) return val(p);
        if (l==nullptr) return val(p);
        if (p<=m) return min(val(p),l->query(p));
        return min(val(p),r->query(p));
    }
}*root;

class Solution{
	public:
	ll N, M, K;
	vector<vector<pll>> adjLst;
	vector< pll > DP1, DP2;
	void basicDijkstra(){
	    priority_queue< pll, vector<pll>, greater<pll> > minPq;
	    DP2[1] = make_pair(0, 1);
	    
	    for (int i = 1; i <= N; i++){
	        minPq.push( make_pair(DP2[i].first, i ));
	        DP1[i] = {DP2[i].first, i};
	    }DP1[1] = make_pair(0, 1); 
	    
	    while (!minPq.empty()){
	        auto [cDist, cNode] = minPq.top(); minPq.pop();
	        if (cDist > DP1[cNode].first) continue;
	        
	        for (auto [nxt, weight]: adjLst[cNode]){
	            if (weight + cDist >= DP1[nxt].first) continue;
	            DP1[nxt] = make_pair(weight + cDist, nxt);
	            minPq.push( make_pair(weight + cDist, nxt ));
	        }
	    }
	}
	void feastable(){
	    cin >> N >> M >> K;
	    adjLst.resize(N + 5);
	    DP1.resize(N + 1, {1e10, 0}); DP2.resize(N + 1, {1e10, 0});
	    for (int i = 1; i <= N; i++) DP1[i].second = i;
	    
	    for (int i = 0; i < M; i++){
	        ll u1, v1, w1; cin >> u1 >> v1 >> w1;
	        adjLst[u1].push_back( make_pair(v1, w1 ));
	        adjLst[v1].push_back( make_pair(u1, w1 ));
	    }
	    basicDijkstra();
	    for (; K > 0; K--){
	        sort(DP1.begin(), DP1.end());
	        root=new node(0, N + 1);
	        for (auto [currWeight, currNode]: DP1){
	            //cout << currNode << '\n';
	            if (currNode == 0) continue;
	                //cout << currNode << '\t' << ch.getVal(currNode) << '\n';
	            DP2[currNode] = make_pair(
	               min(currNode * currNode + root -> query(currNode), currWeight),
	               currNode
	            );
	            //cout << "Add line: " << -2 * currNode << ' ' << currWeight + currNode * currNode << '\n';
	            root -> upd({ -2 * currNode, currWeight + currNode * currNode });
	        }
	        basicDijkstra();
	    }
	    for (int i = 2; i <= N; i++){
	        cout << DP1[i].first << ' ';
	    }
	    
	}
};


int main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int TC = 1;
    Solution p;
    for (; TC > 0; TC--){
		//Solution p; 
		p.feastable();
	}
    
}