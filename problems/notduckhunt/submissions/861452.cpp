// the road to greatness can take you to the edge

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
    int n,k;
    cin>>n>>k;
    vector<int> v(n+1);
    for(int i=1;i<=n;i++){
		cin>>v[i];
	}
	// binary search on the median
	int ans=inf;
	int l=0, r=1e9;
	while(l<r-1){
		int mid=(l+r)/2;
		vector<int> temp(n+1);
		for(int i=1;i<=n;i++){
			if(v[i]>=mid){
				temp[i]=1;
			}
			else{
				temp[i]=-1;
			}
		}
		vector<int> pref(n+1);
		pref[0]=0;
		for(int i=1;i<=n;i++){
			pref[i]=pref[i-1]+temp[i];
		}
		bool check=0;
		int anstemp=inf;
		for(int i=k;i<=n;i++){
			anstemp=min(anstemp,pref[i-k]);
			if(pref[i]-anstemp>0){
				check=1;
				break;
			}
		}
		
		if(check){
			l=mid;
		}
		else{
			r=mid;
		}
	}
	cout<<l;
    return 0;
}
