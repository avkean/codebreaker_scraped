#include <bits/stdc++.h>
#include <csignal>
#include <unordered_map>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) 
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	ll n; cin >> n;
	vector<ll> v(n);
	REP(i, 0, n-1) cin >> v[i];
	priority_queue<ll, vector<ll>, greater<ll>> pq;
	ll sum = 0;
	REP(i, 0, n-1){
		pq.push(v[i]);
		sum += v[i];
		while (sum < 0){
			sum -= pq.top();
			pq.pop();
		}
	}
	cout << (ll)pq.size();
}