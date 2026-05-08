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
    int arr[n];
    for(int i=0;i<n;i++){
		cin>>arr[i];
		arr[i]=abs(314159-arr[i]);
	}
	if(n==1){
		if(arr[0]<=m) cout<<1;
		else cout<<0;
		return 0;
	}
	sort(arr,arr+n);
	int ans=0;
	int i=0;
	while(m>0){
		m-=arr[i];
		if(m<0) break;
		ans++;
		i++;
	}
	cout<<ans;
    return 0;
}
