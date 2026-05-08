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

// debugging
#define out(x) cerr<<#x<<" is "<<x<<'\n';
#define out2(x,y) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<'\n';
#define out3(x,y,z) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<'\n';
#define out4(w,x,y,z) cerr<<#w<<" is "<<w<<" "<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<'\n';
#define outv(a) for(auto &i:a)cerr<<i<<" ";cerr<<'\n';
#define ooga cerr<<"ooga booga\n";

// typedefs
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pi;
typedef pair<string, ll> psi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

signed main(){
    fastio();
    int r,c,q;
    cin>>r>>c>>q;
    int grid[r][c];
    for(int i=0;i<r;i++){
		for(int j=0;j<c;j++){
			cin>>grid[i][j];
		}
	}
	int psum[c][r+1];
	for(int i=0;i<c;i++){
		psum[i][0]=0;
	}
	for(int i=0;i<c;i++){
		for(int j=0;j<r;j++){
			psum[i][j+1]=psum[i][j]+grid[j][i];
		}
	}
	while(q--){
		int ans=0;
		for(int i=0;i<c;i++){
			int x;
			cin>>x;
			ans+=psum[i][x];
		}
		cout<<ans<<'\n';
	}
    return 0;
}
