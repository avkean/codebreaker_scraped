#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define int long long
#define pb push_back
#define f first
#define s second
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back
#define mt make_tuple
#define pll pair<int,int>

signed main(){
	int n;cin>>n;
	vector<int> v(n), ans(n);
	for(int i=0;i<n;i++){
		cin>>v[i];
	}
	ans[0]=0;
	int mx=v[0];
	for(int i=1;i<n;i++){
		ans[i]=max(ans[i-1], (mx-v[i]+1)/2);
		mx=max(mx, v[i]);
	}
	for(int i=0;i<n;i++){
		cout<<ans[i]<<" ";
	}
}
