#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
signed main(){
	int n, m;cin>>n>>m;
	vector<int> p2(n+5, 1);
	for(int i=1;i<=n;i++){
		p2[i]=p2[i-1]*2%m;
	}
	vector<int> v(n);
	for(int i=0;i<n;i++){
		char c;cin>>c;
		if(c=='P')v[i]=1;
		else v[i]=-1;
	}
	int ans=0;
	auto calc=[&](int rem, int mx, int mn, int c)->int{
		if(mx - mn > 2)return 0;
		if(mx - mn == 2){
			if(c==mx or c==mn)return p2[rem/2];
			else return p2[(rem+1)/2];
		}
		else {
			return p2[rem/2]+p2[(rem+1)/2]-1;
		}
	};
	int mx=0, mn=0, c=0;
	for(int i=0;i<n;i++){
		if(v[i]==1)ans=(ans+calc(n-i-1, max(mx,c-1),min(mn,c-1),c-1))%m;
		c+=v[i];
		mx=max(mx,c);
		mn=min(mn, c);
	}
	cout<<(ans+1)%m;
}
