#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define vi vector<ll>
#define vii vector<pair<ll,ll>>
#define ti tuple<ll,ll,ll>
#define tii tuple<ll,ll,ll,ll,ll>
#define pqi priority_queue<ll>
#define dqi deque<int>
#define si set<ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define nl '\n'
#define cma <<','<<
ll mod = 998244353;
ll inf = 1e18;
const ll maxn = 5005;

auto cmp = [](ti a, ti b){
	ll a1,a2,a3,b1,b2,b3;
	tie(a1,a2,a3) = a;
	tie(b1,b2,b3) = b;
	if(a2!=b2) return a2 > b2;
	else if(a1!=b1) return a1 > b1;
	else return a3 > b3;
};

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	multiset<ti> s;  //place, time, index
	priority_queue<ti, vector<ti>, decltype(cmp) > q(cmp);  
	
	ll n,k,m; cin >> n >> k >> m;
	rep(i,1,k+1){
		ll x; cin >> x;
		s.insert({x,0,i});
	}
	while(m--){
		ll t,st,ed; cin >> t >> st >> ed;
		ll id;
		while(!q.empty() && t >= get<1>(q.top())){
			s.insert(q.top());
			q.pop();
		}
		ll wait = 0;
		if(s.empty()){
			ll nextt = get<1>(q.top());
			wait = nextt - t;
		}
		while(!q.empty() && t + wait >= get<1>(q.top())){
			s.insert(q.top());
			q.pop();
		}
		
		auto it = s.lower_bound({st,0,0});
		if(it == s.end()){
			it--;
			ll waitplace = get<0>(*it);
			it = s.lower_bound({waitplace,0,0});
			ti taxi = *it;
			id = get<2>(taxi);
			wait += abs(waitplace - st);
			cout << id << ' ' << wait << nl;
			s.erase(it);
			q.push({ed,t + wait + abs(ed-st),id});
		}else{
			ll place1,t1,i1;
			tie(place1,t1,i1) = *it;
			if(it == s.begin()){
			//	cout << place1 cma t1 cma i1 << nl;
				wait += abs(place1 - st);
				cout << i1 << ' ' << wait << nl;	
				s.erase(it);
				q.push({ed, t + wait + abs(ed-st), i1});
			}else{
				it--;
				ll place2 = get<0>(*it);
				it = s.lower_bound({place2,0,0});
				ll t2,i2;
				tie(place2,t2,i2) = *it;
				
				ti taxi;
				if(abs(place2 - st) < abs(place1 - st)){
					taxi = {place2,t2,i2};
				}else if(abs(place1-st) < abs(place2-st)){
					taxi = {place1,t1,i1};
				}else if(t1 < t2){
					taxi = {place1,t1,i1};
				}else if(t2 < t1){
					taxi = {place2,t2,i2};
				}else if(i1 < i2){
					taxi = {place1,t1,i1};
				}else{
					taxi = {place2,t2,i2};
				}
				
				wait += abs(get<0>(taxi) - st);
				cout << get<2>(taxi) << ' ' << wait << nl;
				s.erase(s.find(taxi));
				q.push({ed, t + wait + abs(st-ed), get<2>(taxi)});
			}
			
		}
		
	}
	
	
}

/*
10 1 5
3
5 2 8
9 10 3
11 2 1
16 8 4
21 3 2


*/