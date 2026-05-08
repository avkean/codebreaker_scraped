#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}


int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n,r;
	cin >> n >> r;
	
	vector<int> c(n);
	rep(i,0,n){
		cin >> c[i];
	}
	
	vector<vector<int>> pos(r + 1);
	rep(i,0,n){
		pos[c[i]].pb(i);
	}
	
	auto check = [&](int h){
		priority_queue<int> pq;
		
		for(int i = r; i >= 1; i--){
			if(pq.size() < h){
				pq.push(pos[i].back());
				continue;
			}
			
			int cur = pos[i].size() - 1;
			while(cur >= 0 && pos[i][cur] > pq.top()){
				cur--;
			}
			
			if(cur < 0){
				return false;
			}
			
			pq.push(pos[i][cur]);
			if(pq.size() > h){
				pq.pop();
			}
		}
		return true;
	};
	
	int hi = r, lo = 0;
	while(hi - lo > 1){
		int m = (hi + lo) / 2;
		if(check(m)){
			hi = m;	
		}else{
			lo = m;
		}
	}
	
	cout << hi;
	
}