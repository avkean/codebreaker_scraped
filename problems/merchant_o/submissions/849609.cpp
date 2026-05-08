#include <bits/stdc++.h>
using namespace std;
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
#define mt make_tuple
#define pll pair<int,int>
#define int long long
signed main(){
	int n,l;cin>>n>>l;
	vector<int> b(n), s(n);
	for(int i=0;i<n;i++)cin>>b[i]>>s[i];
	multiset<int> ms;
	int y=0;
	for(int i=0;i<n;i++){
		ms.insert(-b[i]);
		y += s[i];
		ms.insert(-s[i]);
		if(i >= l){
			ms.erase(ms.begin());
			y += *prev(ms.end());
			ms.erase(prev(ms.end()));
		}
		/*for(auto it: ms){
			cout<<it<<" ";
		}
		cout<<"  y is "<<y;
		cout<<endl;*/
	}

	for(int i=0;i<min(l, n);i++){
		y += *prev(ms.end());
		ms.erase(prev(ms.end()));
	}
	cout<<y;
}
