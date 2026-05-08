#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
int main(){
  ll n, x, y;
  cin >> n >> x >> y;
  
  ll a[n+1], b[n+1];
  vector < pair <ll, ll> > d;
  for (ll i = 1; i <= n; ++i){
    cin >> a[i] >> b[i];
    d.pb({a[i] - b[i], i});
  }
  if (x == 0 && y == 0){
  	cout << 0 << "\n";
	return 0;
  }
  //a[i] - b[i] < 0: a[i] < b[i], more optimal to buy before sale
  //hence smaller delta -> buy before sale
  
  //let there be 2 elements i and j where d[i] <= d[j].
  //if we buy i before sale and j after sale: a[i] + b[j] (more optimal)
  //i after sale and j before sale: b[i] + a[j]
  //a[i] + b[j] <= b[i] + a[j]
  //a[i] - b[i] <= a[j] - b[j]
  //d[i] <= d[j]
  
  //so yes this is always optimal
  
  sort(d.begin(), d.end());
  
  ll prefix[n+1]; //min cost of buying x elements from a prefix of d
  //memset(prefix, 60, sizeof(prefix));
  for (ll i = 0; i <= n; ++i) prefix[i] = LLONG_MAX;
  priority_queue <ll> pq;
  if (x == 0) prefix[0] = 0;
  ll sum = 0;
  for (ll i = 1; i <= n; ++i){
	if (x == 0){
		prefix[i] = 0;
		continue;
	}
    ll curIdx = d[i-1].second;
    pq.push(a[curIdx]);
    sum += a[curIdx];
    
    while (pq.size() > x){
      sum -= pq.top();
      pq.pop();
    }
    
    if (pq.size() == x) prefix[i] = sum;
  }
  
  ll suffix[n+2]; //min cost of buying y elements from suffix of d
  //memset(suffix, 60, sizeof(suffix));
  for (ll i = 0; i <= n+1; ++i) suffix[i] = LLONG_MAX;
  priority_queue <ll> wocao;
  sum = 0;
  if (y == 0) suffix[n+1] = 0;
  for (ll i = n; i >= 1; --i){
	if (y == 0){
		suffix[i] = 0;
		continue;
	}
    ll curIdx = d[i-1].second;
    wocao.push(b[curIdx]);
    sum += b[curIdx];
    
    while (wocao.size() > y){
      sum -= wocao.top();
      wocao.pop();
    }
    
    if (wocao.size() == y) suffix[i] = sum;
  }
  
  ll minCost = LLONG_MAX;
  //brute force all split points
  for (ll i = 1; i <= n+1; ++i){
	  if (prefix[i-1] == LLONG_MAX || suffix[i] == LLONG_MAX) continue;
	  minCost = min(minCost, prefix[i-1]+suffix[i]);
  }
  
  cout << minCost << "\n";
}