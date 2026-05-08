#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	ll n,d,k;
	cin >> n >> d >> k;
	vector<ll> a(n);
	for(ll &x : a) cin >> x;
	sort(a.begin(),a.end());
	priority_queue<ll,vector<ll>> pq;
	int ans = 0;
	ll sum = 0;
	for(int i=0;i<n;i++){
		sum += a[i];
		pq.emplace(a[i]);
        while(!pq.empty() && sum > d && k > 0){
            sum -= (pq.top()+1)/2;
            pq.pop();
            k--;
        }
        if(sum > d) break;
		ans++;
	}
	cout << ans;
}
