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
    int h,w;
    cin>>h>>w;
    vector<string> a(h),b(h);
    for(int i=0;i<h;i++) cin>>a[i];
    for(int i=0;i<h;i++) cin>>b[i];
    
    for(int s=0;s<h;s++){
		for(int t=0;t<w;t++){
			bool check=1;
			for(int i=0;i<h;i++){
				for(int j=0;j<w;j++){
					if(a[(i+s)%h][(j+t)%w]!=b[i][j]){
						check=0;
						break;
					}
				}
				if(!check) break;
			}
			if(check){
				cout<<"Yes";
				return 0;
			}
		}
	}
	cout<<"No";
    return 0;
}
