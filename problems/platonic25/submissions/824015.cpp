#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second
#define ii pair<ll, ll>
#define iii tuple<ll, ll, ll>
#define vll vector<ll>
#define eb emplace_back

#define rep(i,a,b) for (ll i = (a); i<(b); i++)
#define reps(i,a,b) for (ll i = (a); i<=(b); i++)
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)
#define backreps(i,a,b) for (ll i = (a); i>=(b); i--)
#define each(i,j) for (auto i : j)
#define all(x) (x).begin(), (x).end()

const ll MOD = 1e9+7;
const bool dbg = 1;
const bool tc = 0;

template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

/////////////////////////////////////

const ll maxn = 3e5+23;
ll n, k, alr_cleared = 0;
ll arr[maxn], brr[maxn];

vector<ii> temp[maxn], v[maxn]; // day it will die if not healed, hp points away from +1

bool check(ll m) {
	
	rep(i,0,k+1) v[i] = temp[i];
	
	ll day=2, cleared = alr_cleared;
	
	rep(curr_death, 2, k+1) {
		
		auto it = 0;
		
		while (it < v[curr_death].size()) {
			
			if (day > k) break;
			
			auto [curr_hp, id] = v[curr_death][it];
			
			if (curr_death<day) return false;
			day++;
			ll next_death = curr_death + (curr_hp+m)/brr[id];
			if (next_death > k) {
				cleared++;
				if (cleared == n) {
					return true;
				}
			}
			else {
				ll next_hp = (curr_hp+m)%brr[id];
				v[next_death].eb(next_hp, id);
			}
			
			it++;
		}
		
	}
	
	return false;
}

void solve() {
	
	cin >> n >> k;
	
	rep(i,0,n) cin >> arr[i];
	rep(i,0,n) cin >> brr[i];
	
	rep(i,0,n) {
		if (arr[i]/brr[i]+2>k) alr_cleared++;
		else temp[arr[i]/brr[i]+2].eb(arr[i]%brr[i], i);
	}
	
	if (alr_cleared == n) {
		cout << 0;
		return;
	}
	
	ll lo=0, hi=1e9, ans=-1;
	while (lo <= hi) {
		ll mid = (lo+hi)/2;
		
		if (check(mid)) {
			ans = mid;
			hi = mid-1;
		}
		else lo = mid+1;
	}
	
	cout << ans;
	return;
}

int main() {
	
    ios_base::sync_with_stdio(0);
    cin.tie(0);
	
	ll t;
	if (tc) cin >> t;
	else t=1;
	
	while (t--) solve();
    
    return 0;
}
 