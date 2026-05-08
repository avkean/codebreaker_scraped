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

int arr[200005];
int n,mod;

long long binpow(long long a, long long b) {
    a %= mod;
    long long res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

struct node{
	node *l = nullptr, *r = nullptr;
	int s,e,m;
	int val;
	
	node(int _s, int _e){
		s = _s;
		e = _e;
		m = (s+e)/2;
		if(s == e){
			val = arr[s] % mod;
		}else{
			l = new node(s,m);
			r = new node(m+1,e);
			val = ((l->val % mod) * binpow(10,e-m) + r->val%mod) % mod;
		}
	}
	
	int query(int qs, int qe){
		//cout << val << endl;
		
		if(qs <= s && e <= qe){
			return val % mod;
		}
		if(qe <= m){
			return l->query(qs,qe);
		}
		if(qs > m){
			return r->query(qs,qe);
		}
		return ((l->query(qs,m)%mod) * binpow(10,qe-m) + (r->query(m+1,qe)%mod))%mod;
	}
	
	void update(int x, int v){
		if(s == e){
			val = v;
			return;
		}
		if(x <= m){
			l->update(x,v);
		}else{
			r->update(x,v);
		}
		
		val = ((l->val % mod) * binpow(10,e-m) + r->val%mod) % mod;
	}
};

void solve(){
	int n;cin>>n>>mod;
	f(i,n){
		char temp;cin>>temp;
		arr[i] = temp - '0';
	}
	node segtree(0,n-1);
	//cout << segtree.query(0,n-2);
	
	int Q;cin>>Q;
	f(i,Q){
		int q,v,x;cin>>q>>v>>x;
		if(q == 1){
			cout << segtree.query(v-1,x-1) << endl;
		}else{
			segtree.update(v-1,x);
		}
	}
	
}

signed main(){
	haruka;
	solve();
}
