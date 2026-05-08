#include <bits/stdc++.h>
using namespace std;
#define pll pair<long long, long long>
#define int long long
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back

void solve(){
	int n;cin>>n;
	vector<int> occ(n), a(n);
	for(int i=0;i<n;i++){
		int c;cin>>c;
		c--;
		a[i]=c;
		occ[c]=i;
	}
	int inv=0;
	for(int i=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			if(a[j] < a[i])inv++;
		}
	}
	if(n % 2 == 0) for(int i=0;i<n/2;i++){
		if(occ[i] != n-1-occ[n-i-1]){
			cout<<"NO\n";
			return;
		}
	}
	if(inv % 2 == 0)cout<<"YES\n";
	else cout<<"NO\n";
}

signed main(){
	int q;cin>>q;
	while(q--){
		solve();
	}
}
