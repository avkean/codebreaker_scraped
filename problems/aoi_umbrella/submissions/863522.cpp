//#pragma GCC optimize("O3, unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(),a.end()
#define f(a) for(ll _ = 0; _<a; _++)
#define fa(i,a) for(ll i = 0; i<a; i++)
#define fab(i,a,b) for(ll i = a; i<b; i++)
#define rf(a) for(ll _ = (a)-1; _>=0; _--)
#define rfa(i,a) for(ll i = (a)-1; i>=0; i--)
#define rfab(i,a,b) for(ll i = (b)-1; i>=a; i--)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2

using namespace std;
vector<pll> adj[200001];
bool check[200001];

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n, m; cin>>n>>m;
	
	fa(i,m){
		ll a, b, w; cin>>a>>b>>w;
		adj[a].pushb(mp(b,w));
		adj[b].pushb(mp(a,w));
	}
	vll dist(n+1,inf), visited(n+1,0);
	priority_queue<pll, vector<pll>, greater<pll>> pq;
	pq.push({0,n});
	dist[n] = 0;
	while(!pq.empty()){
		auto [cdist, ce] = pq.top();
		pq.pop();
		if(visited[ce]==0){
			for(auto [i,j]:adj[ce]){
				ll dis = cdist + j;
				if(!visited[i]&&dist[i]>dis){
					dist[i] = dis;
					pq.push({dist[i], i});
				}
			}
			visited[ce] = 1;
		}
	}
	queue<pll> q;    
    q.push({1,0});
    check[1] = true;
    vll res(n+1,inf);
    while (!q.empty()) {
        auto [cur,d] = q.front();
        q.pop();
		if(d>n) continue;
        res[d] = min(res[d], dist[cur]);
        for (auto [i,j]:adj[cur]) {
            if (!check[i]) {
                check[i] = true;
                q.push({i,d+1});
            }
        }
    }
	ll flag = 1;
	fab(i,1,n+1){
		if(res[i]==0) flag = 0;
		if(flag) cout<<res[i]<<" ";
		else cout<<0<<" ";
	}
	return 0;
}
