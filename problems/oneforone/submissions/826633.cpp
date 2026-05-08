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
	vector<int> v(n);
	for(int i=0;i<n;i++)cin>>v[i];
	sort(all(v));
	int amn=0, amx=0;
	for(int i=n-1;i>=0;i-=2){
		amn+=v[i];
	}
	for(int i=n-1;i>=n/2;i--){
		amx+=v[i];
	}
	cout<<amn<<" "<<amx;
}
