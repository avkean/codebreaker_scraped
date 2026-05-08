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
#define mem(v,x) memset((v),(long long)(x), sizeof(v))
#define inf LLONG_MAX/20

void solve(){
	int n,c;cin>>n>>c;
	int res = 0;
	vector<int> s;
	vector<int> v;
	f(i,n){
		int si,vi;cin>>si>>vi;
		s.pb(si);
		v.pb(vi);
	}
	int secondHalf = n - (n/2);
	vector<pair<int,int> > a,b;
	for (int i = 0; i < (1 << secondHalf); i++){
		int sums = 0;
		int sumv = 0;
    	for (int j = 0; j < secondHalf; j++)
        	if (i & (1<<j)){
				sums += s[n/2 + j];
				sumv += v[n/2 + j];
        	}
		
		if(sums <= c){
			b.pb({sums,sumv});
			res = max(res,sumv);
		}
    }


	for (int i = 0; i < (1 << (n/2)); i++) {
		int sums = 0;
		int sumv = 0;
		for (int j = 0; j < (n/2); j++)
			if (i & (1 << j)) {
				sums += s[j];
				sumv += v[j];
			}
		if(sums <= c){
			a.pb({sums,sumv});
			res = max(res,sumv);
		}

	}

	sort(all(a),greater<pi>()); sort(all(b));
	a.pop_back(); 
	int i = 0; int pmax = 0;
	for(auto item : a){
		int sv = item.first; int vv = item.second;
		while(b[i].first <= c-sv && i < sz(b)){//c - sv represents the current difference we can afford, gets greater as
			pmax = max(pmax,b[i].second);
			i += 1;
		}
		//cout << vv << endl;
		res = max(res,vv + pmax);
	}
	cout << res;
}
signed main(){
	haruka;
	solve();
}