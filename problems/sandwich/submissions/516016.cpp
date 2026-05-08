#include<bits/stdc++.h>
using namespace std;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
int rand_int(int l,int r){
    return l+(int)(rng()%(r-l+1));
}

#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
const int maxn = 2500005;
inline void read(int & x) {
    x = 0;
    char ch = getchar(); //change getchar to getchar_unlocked when submitting
    while (!(ch & 16)) {
        //keep reading while current character is whitespace
        ch = getchar();
    }
    while (ch & 16) {
        //this will break when ‘\n’ or ‘ ‘ is encountered
        x = (x << 3) + (x << 1) + (ch & 15);
        ch = getchar();
    }
}

template<class T,
    class Cmp = std::greater<T>>
struct RMQ {
    const Cmp cmp = Cmp();
    static constexpr unsigned B = 64;
    using u64 = unsigned long long;
    int n;
    std::vector<std::vector<T>> a;
    std::vector<T> pre, suf, ini;
    std::vector<u64> stk;
    RMQ() {}
    RMQ(const std::vector<T> &v) {
        init(v);
    }
    void init(const std::vector<T> &v) {
        n = v.size();
        pre = suf = ini = v;
        stk.resize(n);
        if (!n) {
            return;
        }
        const int M = (n - 1) / B + 1;
        const int lg = std::__lg(M);
        a.assign(lg + 1, std::vector<T>(M));
        for (int i = 0; i < M; i++) {
            a[0][i] = v[i * B];
            for (int j = 1; j < B && i * B + j < n; j++) {
                a[0][i] = std::min(a[0][i], v[i * B + j], cmp);
            }
        }
        for (int i = 1; i < n; i++) {
            if (i % B) {
                pre[i] = std::min(pre[i], pre[i - 1], cmp);
            }
        }
        for (int i = n - 2; i >= 0; i--) {
            if (i % B != B - 1) {
                suf[i] = std::min(suf[i], suf[i + 1], cmp);
            }
        }
        for (int j = 0; j < lg; j++) {
            for (int i = 0; i + (2 << j) <= M; i++) {
                a[j + 1][i] = std::min(a[j][i], a[j][i + (1 << j)], cmp);
            }
        }
        for (int i = 0; i < M; i++) {
            const int l = i * B;
            const int r = std::min(1U * n, l + B);
            u64 s = 0;
            for (int j = l; j < r; j++) {
                while (s && cmp(v[j], v[std::__lg(s) + l])) {
                    s ^= 1ULL << std::__lg(s);
                }
                s |= 1ULL << (j - l);
                stk[j] = s;
            }
        }
    }
    T operator()(int l, int r) {
        if (l / B != (r - 1) / B) {
            T ans = std::min(suf[l], pre[r - 1], cmp);
            l = l / B + 1;
            r = r / B;
            if (l < r) {
                int k = std::__lg(r - l);
                ans = std::min({ans, a[k][l], a[k][r - (1 << k)]}, cmp);
            }
            return ans;
        } else {
            int x = B * (l / B);
            return ini[__builtin_ctzll(stk[r - 1] >> (l - x)) + l];
        }
    }
};

int n,q,a[maxn];
int ql[maxn],qr[maxn];
vector<int> add[maxn];
int lt[maxn],rt[maxn],f[maxn],dl[maxn],dr[maxn];
ll lc[maxn],rc[maxn];

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);cout.tie(NULL);
    read(n);read(q);
    for(int i=1;i<=n;i++) read(a[i]);

    vector<ll> al(n),ar(n);
    for(int i=1;i<=n;i++) al[i-1]=1LL*a[i]*n+n-i,ar[i-1]=1LL*a[i]*n+i-1;
    RMQ<ll> L(al),R(ar);

    vector<int> v;
    for(int i=1;i<=n;i++){
        while(!v.empty() && a[v.back()]<a[i]) v.pop_back();
        lt[i]=(v.empty()?0:v.back());
        dl[i]=dl[lt[i]]+1;
        if(!v.empty() && a[v.back()]<=a[i]) v.pop_back();
        lt[i]=(v.empty()?0:v.back());
        v.push_back(i);
    }

    v.clear();
    for(int i=n;i>=1;i--){
        while(!v.empty() && a[v.back()]<a[i]) v.pop_back();
        rt[i]=(v.empty()?n+1:v.back());
        dr[i]=dr[rt[i]]+1;
        if(!v.empty() && a[v.back()]<=a[i]) v.pop_back();
        rt[i]=(v.empty()?n+1:v.back());
        v.push_back(i);
    }

    for(int i=n;i>=1;i--){
        int x=a[i];
        if(!add[x].empty() && rt[i]<add[x].back()) add[x].clear();
        add[x].push_back(i);
        rc[i]=rc[i+1]+(int)add[x].size();
        //cout << rc[i] << ' ';
    }
    //cout << '\n';
    for(int i=1;i<=n;i++) add[i].clear();
    for(int i=1;i<=n;i++){
        int x=a[i];
        if(!add[x].empty() && add[x].back()<lt[i]) add[x].clear();
        f[i]=(int)add[x].size();
        add[x].push_back(i);
        lc[i]=lc[i-1]+(int)add[x].size();
        //cout << lc[i] << ' ';
    }
    //cout << '\n';
    for(int i=1;i<=q;i++){
        int l,r;read(l);read(r);
        int lx=n-L(l-1,r)%n,rx=R(l-1,r)%n+1;
        ll res=0;
        res+=lc[r]-lc[lx-1]+rc[l]-rc[lx];
        res-=1LL*f[lx]*(f[rx]-f[lx]+1);
        //cout << res[id] << '\n';
        res+=2*(r-l+1)-(dr[l]-dr[lx]+dl[r]-dl[rx]+2*(f[rx]-f[lx]+1));
        //cout << dl[l] << ' ' << dl[lx[id]] << ' ' << dr[i] << ' ' << dr[rx[id]] << '\n';
        cout << res << '\n';
    }
}

