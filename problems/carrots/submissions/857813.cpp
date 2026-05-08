#include <bits/stdc++.h>
using namespace std;
#define int long long 

struct carrot {
	int val, gain, parts;
	bool operator<(const carrot& other) const {
		return gain < other.gain;
	}
};

int cost(int a, int parts) {
	int q=a/parts, r=a%parts;
	return (parts-r)*q*q + r*(q+1)*(q+1);
}

int gain(int a, int parts) {
	return cost(a, parts)-cost(a, parts+1);
}

int n, k, ans=0;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin>>n>>k;
	priority_queue<carrot> pq;
	for (int i=0;i<n;i++) {
		int tmp; cin>>tmp;
		ans += tmp*tmp;
		pq.push({tmp, gain(tmp, 1), 1});
	}
	
	int extra = k-n;
	while (extra--) {
		auto cur = pq.top();
		pq.pop();
		ans-=cur.gain;
		cur.parts++;
		cur.gain = gain(cur.val, cur.parts);
		pq.push(cur);
	}
	
	cout<<ans<<'\n';
}