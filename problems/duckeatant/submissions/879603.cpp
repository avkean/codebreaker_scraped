#include <bits/stdc++.h>

using namespace std; //std stands for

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

int arr[(long long)1e5 + 5];

pair<int, int> combine(pair<int, int> a, pair<int, int> b) {
    if (a.first < b.first) 
        return a;
    if (b.first < a.first)
        return b;
    return make_pair(a.first, a.second + b.second);
}


struct node{
    node *l = nullptr, *r = nullptr;
    int s, e, m;
    
    int val; //this is the gcd
    pi mnx;//this is the minimum

    node(int _s, int _e){
        s = _s;
        e = _e;
        
        m = (s+e)/2;
        
        if (s == e){
            //if leaf node
            val = arr[s];
            mnx = {arr[s],1};
        }
        else{
            l = new node(s, m);
            r = new node(m+1, e);
            
            val = __gcd(l->val,r->val);
            mnx = combine(l->mnx,r->mnx);
        }
    }
    
    pi queryMin(int qs, int qe){
        if (qs <= s && e <= qe){
            //completely covered
            return mnx;
        }
        
        if (qe <= m){
            //only reaches left child
            return l->queryMin(qs, qe);
        }
        if (qs > m){
            //only reaches right child
            return r->queryMin(qs, qe);
        }
        
        //reaches both children
        return combine(l->queryMin(qs, m), r->queryMin(m+1, qe));
    }
    
    int queryGCD(int qs, int qe){
        if(qs <= s && e <= qe){
            return val;
        }
        if(qe <= m){
            return l->queryGCD(qs,qe);
        }
        if(qs > m){
            return r->queryGCD(qs,qe);
        }
        return __gcd(l->queryGCD(qs,m), r->queryGCD(m+1,qe));
    }
    

    void update(int x, int v){
        if (s == e){
            //at the correct leaf node
            val = v;
            mnx = {v,1};
            return;
        }
        
        if (x <= m){
            //update loc is in left node
            l->update(x, v);
        }
        else{
            //update loc is in right node
            r->update(x, v);
        }
        
        //update your own value after children are updated
        val = __gcd(l->val,r->val);
        mnx = combine(l->mnx,r->mnx);
    }
};

void solve(){
	int n;cin>>n;
    f(i,n){
        cin>>arr[i];
    }
    node segtree(0,n-1);
    int Q;cin>>Q;
    f(i,Q){
        int l,r;cin>>l>>r;
        int _gcd = segtree.queryGCD(l-1,r-1);
        pi _min = segtree.queryMin(l-1,r-1);
    if(_gcd == _min.first){
            cout << (r-l + 1) - _min.second << endl;
        }else if(l == r){
            cout << 0 << endl;
        }else{
            cout << (r-l+1) << endl;
        }
    }
}
signed main(){
	haruka;
	solve();
}