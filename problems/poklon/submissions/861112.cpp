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

int ft[500006]; //segtree array lol
int n;
int query(int p){
	int sum = 0;
	for(; p; p -= (p&-p)) sum += ft[p];
	return sum;
}

void update(int p, int v){
	for(; p <= n; p += (p & -p)) ft[p] += v;
}

void solve(){
	int q;cin>>n>>q;
	vector<int> v;
	map<int,vector<int> > prev;//the previous value of v[i]
	v.pb(-1);
	f(i,n){
		int temp;cin>>temp;
		v.pb(temp);
	}
	
	vector<pi> queries;
	deque<pi> qsort;
	map<pi,int> res;
	f(i,q){
		int l,r;cin>>l>>r;
		queries.pb({l,r});
		qsort.pb({r,l});
	}
	
	sort(all(qsort));
	mem(ft,0);
	for(int i = 1; i <= n; i++){
		prev[v[i]].pb(i);
		if(sz(prev[v[i]]) >= 4){
			update(prev[v[i]][sz(prev[v[i]]) - 4],1);
		}
		if(sz(prev[v[i]]) >= 3){
			update(prev[v[i]][sz(prev[v[i]]) - 3],-2);
		}
		
		if(sz(prev[v[i]]) >= 2){
			update(prev[v[i]][sz(prev[v[i]]) - 2],1);
		}
		
		if(!qsort.empty()){
			while(qsort.front().first == i){
				res[{qsort.front().second,qsort.front().first}] = query(qsort.front().first) - query(qsort.front().second - 1);
				//cout << qsort.front().second << " " << qsort.front().first << endl;
				//cout << segtree.query(qsort.front().second, qsort.front().first) << endl;
				qsort.pop_front();
				if(qsort.empty()) break;
			}
		}else{
			break;
		}
		
	}
	for(auto item : queries){
		cout << res[item] << endl;
	}
}

signed main(){
	haruka;
	solve();
}