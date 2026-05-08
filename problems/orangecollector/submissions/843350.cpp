#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define vvi vector<vi>
#define pii pair<int, int>
#define fi first
#define se second
const int N = 1e5 + 5;
struct node{
	int nl,nr,nm,val=0;
	node *l, *r;
	node(int _l, int _r) {
		nl = _l;
		nr = _r;
		nm = (nl+nr)>>1;
		if(nl<nr) {
			l = new node(nl, nm);
			r = new node(nm+1, nr);
		}
	}
	
	void upd(int p, int v) {
		if(nl==nr) val = max(val,v);
		else {
			if(p <= nm) l->upd(p, v);
			else r->upd(p, v);
			val = max(l->val, r->val);
		}
	}
	
	int query(int ql, int qr) {
		if(nl>qr || nr<ql) return 0;
		if(nl==ql && nr==qr) return val;
		return max(l->query(ql,min(qr,nm)),
				   r->query(max(ql,nm+1),qr));
	}
};

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,ans=LLONG_MIN; cin>>n;
    vector<node*> seg(18);
    rep(i,0,17) seg[i]=new node(1,N);
    rep(j,1,n) {
        int a,c,l,r;
        cin>>a>>c>>l>>r;
        int best = 0;
        rep(i,0,17) {
            if((c>>i)&1) best = max(best, seg[i]->query(l,r));
        }
        
        best+=a;
        ans=max(ans, best);
        rep(i,0,17) {
            if((c>>i)&1) seg[i]->upd(c,best);
        }
    }
    cout << ans;
    return 0;
}

