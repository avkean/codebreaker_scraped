#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))
#define inf LLONG_MAX/20

int m,s,k;
vector<int> pfx;
vector<int> a;
vector<int> b;

bool check(int x){
	//checks if all value pairs are under x
	int res = 0;
	f(i,m){
		int cur = x-a[i];
		auto it = upper_bound(all(b),cur);
		res += distance(b.begin(),it);
	}
	if(res >= k){
		return true;
	}else{
		return false;
	}
}

void solve(){
	cin>>m>>s>>k;
	f(i,m){
		int temp;cin>>temp;
		a.pb(temp);
	}

	f(i,s){
		int temp;cin>>temp;
		b.pb(temp);
	}

	sort(all(a)); 
	sort(all(b));

	int pf = 0;
	f(i,s){
		pf += b[i];
		pfx.pb(pf);
	}

	int l = 0; int r = INT_MAX;
	while(l < r){
		int mid = (l+r)/2;
		if(check(mid)){
			r = mid;
		}else{
			l = mid+1;
		}
	}

	//cout << l << endl;

	int res = 0;
	int combos = 0;
	f(i,m){
		int cur = l-a[i];
		auto it = lower_bound(all(b),cur);
		int z = distance(b.begin(),it);//the index at which the upper bound is reached
		combos += z;
		if(z > 0) res += pfx[z-1] + (z * a[i]);
	}
	if(combos < k){
		res += (k-combos) * l;
	}
	cout << res;
}

signed main(){
	haruka;
	solve();
}
