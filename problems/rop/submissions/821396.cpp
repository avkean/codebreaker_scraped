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
    int n,q;
    cin>>n>>q;
    int arr[n];
    for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	int pl[n+1];
	int pr[n+1];
	// init for pl (pre-left)
	pl[0]=0;
	pl[1]=0;
	pl[2]=1;
	// init for pr (pre-right)
	pr[n]=0;
	pr[n-1]=1;
	
	int prevl=abs(arr[1]-arr[0]);
	for(int i=2;i<n;i++){
		int curr=abs(arr[i]-arr[i-1]);
		if(curr<prevl){
			pl[i+1]=pl[i]+1;
		}
		else{
			pl[i+1]=pl[i]+curr;
		}
		prevl=curr;
	}
	
	int prevr=abs(arr[n-1]-arr[n-2]);
	for(int i=n-2;i>=1;i--){
		int curr=abs(arr[i]-arr[i-1]);
		if(curr<prevr){
			pr[i]=pr[i+1]+1;
		}
		else{
			pr[i]=pr[i+1]+curr;
		}
		prevr=curr;
	}
	while(q--){
		int x,y;
		cin>>x>>y;
		if(x<y){
			cout<<pl[y]-pl[x]<<'\n';
		}
		else{
			cout<<pr[y]-pr[x]<<'\n';
		}
	}
    return 0;
}
