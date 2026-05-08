#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>
int n;
vector<int> a(85);

bool f(int u, int y) {
	unordered_set<int> s1;
	set<int> s2;
	s1.insert(0);s2.insert(0);
	int u1;
	for(int i=u;i<=(n+1)/2;i+=2) {
		u1=i+2;
		unordered_set<int> temp;
		for(int j:s1) {
			temp.insert(j+a[i]);
			temp.insert(j-a[i]);
		}
		s1 = move(temp);
	}
	for(int i=u1;i<=n;i+=2) {
		set<int> temp;
		for(int j:s2) {
			temp.insert(j+a[i]);
			temp.insert(j-a[i]);
		}
		s2 = move(temp);
	}
	
	for(int j:s1) {
		if(s2.find(y-j)!=s2.end() || s2.find(y+j)!=s2.end()) {
			return 1;
		}
	}
	return 0;
}
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int x,y;
    cin>>n>>x>>y;
    rep(i,1,n) cin>>a[i];
    
    bool b1= f(1, y);
    if(!b1) cout<<"No";
    else {
		cout << (f(2,x)?"Yes":"No");
	}
    return 0;
}



