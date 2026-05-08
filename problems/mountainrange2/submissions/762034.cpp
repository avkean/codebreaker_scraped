#include <bits/stdc++.h>
#define int long long
#define dbg(x) if(0) cout << #x << " is " << x << endl;
#define debug(x) if(0) cout << #x << " is " << x << endl;

using namespace std; 
const int INF = 1e18;
const int MOD = 1e9 + 7;
const bool dd = 1;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
const int maxN = 2e5 + 5;
struct seg{
    int mx[2*maxN];
    int sm[2*maxN];
    void init(){
        dbg("what")
        memset(mx, 0, sizeof(mx));
        dbg(1)
        memset(sm, 0, sizeof(sm));
        dbg(2)
    }
    void upd(int l, int v){
        l += maxN;
        mx[l] = v;
        sm[l] = v;
        while(l != 0){
            l >>= 1;
            mx[l] = max(mx[2*l], mx[2*l+1]);
            sm[l] = sm[2*l] + sm[2*l+1];
        }
    }
    int get_mx(int l, int r){
        l += maxN;
        r += maxN;
        r++;
        int c = 0;
        while(l != r){
            if(l&1){
                c = max(c, mx[l]);
                l++;
            }
            if(r&1) c = max(c, mx[r-1]);
            l >>= 1;
            r >>= 1;
        }
        return c;
    }
    int get_sm(int l, int r){
        l += maxN;
        r += maxN;
        r++;
        int c = 0;
        while(l != r){
            if(l&1){
                c += sm[l];
                l++;
            }
            if(r&1) c += sm[r-1];
            l >>= 1;
            r >>= 1;
        }
        return c;
    }
}*seggs1, *seggs2, *seggs3;
int ans = 0;
void solve(){
    int N;
    cin >> N;
    dbg("cin N")
    int H[N+5];
    for(int i=1;i<=N;i++) cin >> H[i];
    dbg("cin H")
    seggs1->init();
    dbg("seg1 init")
    int end[N+5];
    int st[N+5];
    memset(st, 0, sizeof(st));
    memset(end, 0, sizeof(end));
    dbg("cin")
    for(int i=1;i<=N;i++){
        end[i] = seggs1->get_mx(H[i]+1, N+1) + 1;
        seggs1->upd(H[i], end[i]);
    }
    seggs1->init();
    for(int i=N;i>=1;i--){
        st[i] = seggs1->get_mx(H[i]+1, N+1) + 1;
        seggs1->upd(H[i], st[i]);
    }
    dbg("lis")
    seggs1->init();
    seggs2->init();
    seggs3->init();
    int ps[N+5];
    for(int i=1;i<=N;i++) ps[H[i]] = i;
    //seggs2 stores end[i] for H[i] > cur 
    //seggs3 stores st[i] for H[i] > cur 
    //seggs1 is 1 iff H[i] < cur 
    for(int i=1;i<=N;i++){
        seggs2->upd(i, end[i]);
        seggs3->upd(i, st[i]);
    }
    dbg("init")
    int res = 0;
    for(int i=1;i<=N;i++){
        seggs2->upd(ps[i], 0);
        seggs3->upd(ps[i], 0);
        int x = ps[i];
        //consider right endpoint x
        int l = 1;
        int r = x;
        while(l < r){
            int m = (l + r) >> 1;
            if(seggs2->get_mx(0, m) + st[x] >= seggs1->get_sm(m, x) - 1) r = m;
            else l = m + 1;
        }
        dbg("bsta 1")
        //find min val s.t. (seggs2->get_mx(0, m) + st[x] >= seggs1->get_sm(m, x) - 1
        //try l, l-1
        res = max({
            res, 
            min(seggs2->get_mx(0, l-1) + st[x], seggs1->get_sm(l-1, x) - 1), 
            min(seggs2->get_mx(0, l) + st[x], seggs1->get_sm(l, x) - 1)
        });
        l = x;
        r = N;
        dbg("chk 1")
        //max val s.t. seggs3->get_mx(m, N) + end[x] >= seggs1->get_sm(x, m) - 1
        while(r > l){
            int m = (l + r + 1) >> 1;
            if(seggs3->get_mx(m, N+1) + end[x] >= seggs1->get_sm(x, m) - 1) l = m;
            else r = m - 1;
        }
        dbg("bsta 2")
        debug(x)
        debug(l)
        debug(seggs1->get_sm(x, l) - 1)
        debug(seggs3->get_mx(l, N+1) + end[x])
        //try l, l+1
        res = max({
            res, 
            min(seggs3->get_mx(l, N+1) + end[x], seggs1->get_sm(x, l) - 1),
            min(seggs3->get_mx(l+1, N+1) + end[x], seggs1->get_sm(x, l+1) - 1)
        });
        dbg("chk 2")
        seggs1->upd(x, 1);
    }
    ans += 2 * res + 1;
    // for(int i=1;i<=N;i++) cout << st[i] << " ";
    // cout << '\n';
    // for(int i=1;i<=N;i++) cout << end[i] << " ";
    // cout << '\n';
    // cout << 2 * res + 1 << '\n';
}
main(){
	seggs1 = new seg();
    seggs2 = new seg();
    seggs3 = new seg();
    int T;
    cin >> T;
    while(T--) solve();
    cout << ans;
}