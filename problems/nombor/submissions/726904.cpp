#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define vi vector<ll>
#define vii vector<pair<int,int>>
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll inf = 1e18;
const ll maxn = 1e5+5;
ll mod = 1e9 + 7;


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	ll n;
	cin >> n;
	
	ll x = inf;
	ll j = 1e6;
	
	auto f = [&](ll a, ll b) {
		return (a*a*a + a*a*b + a*b*b + b*b*b);
	};
	
	rep(i, 0, 1e6 + 1) {
		while (f(i, j) >= n && j >= 0) {
			x = min(x, f(i, j));
			j--;
		}
	}
	cout << x;
		
}


/*


*/

