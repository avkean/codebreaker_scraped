// NAM MÔ A DI ĐÀ PHẬT

#include<bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3","unroll-loops")

// defines
#define int long long
#define inf LLONG_MAX/20
#define fastio() ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb push_back
#define pf push_front
#define popb pop_back
#define popf pop_front
#define fr front
#define bk back
#define fi first
#define se second

// typedefs
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pi;
typedef pair<string, ll> psi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

signed main(){
    fastio();
    int n,m;
    cin>>n>>m;
    vector<int> v(n);
    for(int i=0;i<n;i++){
		cin>>v[i];
	}
	// edge case n==1
	int ans=1;
	if(n==1){
		if(v[0]%m==0) ans++;
		cout<<ans;
		return 0;
	}
	ans=0; // reset
	int half=n/2;
	vector<int> l0,l1;
	l0.pb(0);
	for(int i=0;i<half;i++){
		vector<int> n0,n1;
		for(int j:l0) n0.pb(j);
		for(int j:l1) n0.pb(j);
		for(int j:l0) n1.pb((j+v[i])%m);
		l0=n0;
		l1=n1;
	}
	vector<int> r0,r1;
	r0.pb(0);
	for(int i=half+1;i<n;i++){
		vector<int> n0,n1;
		for(int j:r0) n0.pb(j);
		for(int j:r1) n0.pb(j);
		for(int j:r0) n1.pb((j+v[i])%m);
		r0=n0;
		r1=n1;
	}
	vector<int> R0;
	for(int i:r0) R0.pb(i);
	for(int i:r1) R0.pb(i);
	r0.clear();
	r1.clear();
	r1.pb(v[half]%m);
	for(int i=half+1;i<n;i++){
		vector<int> n0,n1;
		for(int j:r0) n0.pb(j);
		for(int j:r1) n0.pb(j);
		for(int j:r0) n1.pb((j+v[i])%m);
		r0=n0;
		r1=n1;
	}
	vector<int> R1;
	for(int i:r0) R1.pb(i);
	for(int i:r1) R1.pb(i);
	sort(R0.begin(),R0.end());
	sort(R1.begin(),R1.end());
	auto cntp=[&](vector<int> left, vector<int> right){
		int cntans=0;
		for(int l:left){
			int tgt=(m-l)%m;
			auto p1=lower_bound(right.begin(),right.end(),tgt);
			auto p2=upper_bound(right.begin(),right.end(),tgt);
			cntans+=(p2-p1);
		}
		return cntans;
	};
	ans+=cntp(l0,R0)+cntp(l0,R1)+cntp(l1,R0);
	cout<<ans;
    return 0;
}
