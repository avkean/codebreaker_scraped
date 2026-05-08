#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pr;
const int mod = 998244353;
int A, B, ans = 0, m, cnt = 0, used[100005], eecnt, tecnt;
ll n, con, b[100005];
struct Edge {
    ll x, y, z, id;
} e[50005], E[50005], fin[1000005], ee[1005], te[1005];
vector<int> useful[50005];
map<ll, ll> rep, fa;
pr nd[100005];
void Solve(ll n, vector<int> &v) {
    stable_sort(ee + 1, ee + eecnt + 1, [](const Edge & x, const Edge & y) {
        return x.x < y.x;
    });
    reverse(ee + 1, ee + eecnt + 1);

    while (eecnt && !ee[eecnt].x)
        eecnt--;

    reverse(ee + 1, ee + eecnt + 1);
    tecnt = 0;

    for (int i = 1; i <= eecnt; i++)
        if (i == 1 || ee[i].x != ee[i - 1].x)
            te[++tecnt] = ee[i];

    for (int i = 1; i <= tecnt; i++)
        ee[i] = te[i];

    eecnt = tecnt;

    if (!eecnt || ee[1].x >= n) {
        for (int j = 1; j <= cnt; j++)
            if (!used[j])
                rep[nd[j].second] = nd[j].first, used[j] = 1;

        return con += n, void();
    }

    if (2 * ee[1].x >= n) {
        for (int j = 1; j <= cnt; j++) {
            if (!used[j] && nd[j].first >= n - ee[1].x && nd[j].first < ee[1].x) {
                rep[nd[j].second] = nd[j].first, used[j] = 1;
            }
        }

        con += 2 * ee[1].x - n;
    }

    v.push_back(ee[1].id);

    if (eecnt == 1) {
        for (int j = 1; j <= cnt; j++)
            if (!used[j])
                rep[nd[j].second] = nd[j].first % ee[1].x, used[j] = 1;

        return con += min(ee[1].x, n - ee[1].x), void();
    }

    ll w;

    if (n > 2 * ee[1].x)
        w = n - ee[1].x;
    else
        w = n;

    ll cc = min(w, ee[2].x) / ee[1].x;

    if (cc * ee[1].x == min(w, ee[2].x))
        cc--;

    n -= cc * ee[1].x;

    for (int i = 2; i <= eecnt; i++)
        ee[i].x -= cc * ee[1].x;

    for (int j = 1; j <= cnt; j++) {
        if (!used[j])
            nd[j].first %= ee[1].x;
    }

    Solve(n, v);
}
ll gf(ll x) {
    return !fa.count(x) ? x : fa[x] = gf(fa[x]);
}
void Solve(int l, int r, vector<vector<ll>> S) {
    if (l > r || !S.size())
        return ;

    //if(r-l+1>=500)cout<<l<<' '<<r<<'\n';
    if (l == r) {
        for (auto i : S)
            for (int j = 0; j + 1 < i.size(); j++) {
                fin[++m] = {i[j], i[j + 1], E[l].z, 0}, ans = (ans - E[l].z + mod) % mod;
                //cout<<"Adding:"<<i[j]<<' '<<i[j+1]<<' '<<E[l].z<<'\n';
            }

        return ;
    }

    int mid = (l + r) / 2;
    useful[0].clear(), rep.clear();
    eecnt = 0;
    vector<Edge> es;

    for (int j : useful[mid])
        ee[++eecnt] = E[j];

    cnt = 0;

    for (auto i : S)
        for (ll j : i)
            nd[++cnt] = pr(j, j);

    //auto st=clock();
    Solve(n, useful[0]);

    for (int j = 1; j <= cnt; j++)
        used[j] = 0;

    //知道S中每个点的代表元
    vector<vector<ll>> Sl, Sr;

    for (auto i : S) {
        map<ll, vector<ll>> mp;

        for (ll j : i)
            mp[rep[j]].push_back(j);

        vector<vector<ll>> S;
        vector<ll> tor;

        for (auto i : mp) {
            tor.push_back(i.second[0]);

            if (i.second.size() > 1)
                Sl.push_back(i.second);
        }

        if (tor.size() > 1)
            Sr.push_back(tor);
    }

    //auto ed=clock();
    //cout<<ed-st<<'\n';
    Solve(l, mid, Sl), Solve(mid + 1, r, Sr);
}
int main() {
    scanf("%lld%d%d", &n, &A, &B), con = n;

    for (int i = 1; i <= A; i++)
        scanf("%lld%lld", &E[i].x, &E[i].z);

    for (int i = 1; i <= B; i++)
        scanf("%lld%lld%lld", &e[i].x, &e[i].y, &e[i].z), b[++b[0]] = e[i].x, b[++b[0]] = e[i].y;

    sort(E + 1, E + A + 1, [](Edge x, Edge y) {
        return x.z < y.z;
    });

    for (int i = 1; i <= A; i++) {
        ll lstcon = con;
        con = 0, E[i].id = i;
        eecnt = 0;

        for (int j : useful[i - 1])
            ee[++eecnt] = E[j];

        ee[++eecnt] = E[i];
        cnt = 0, Solve(n, useful[i]);
        ans = (ans + (lstcon - con) % mod * E[i].z) % mod;
        sort(useful[i].begin(), useful[i].end());
        useful[i].resize(unique(useful[i].begin(), useful[i].end()) - useful[i].begin());
    }

    con = 0, eecnt = 0, cnt = 0;

    for (int j : useful[A])
        ee[++eecnt] = E[j];

    for (int i = 1; i <= B; i++)
        nd[++cnt] = pr(e[i].x, e[i].x), nd[++cnt] = pr(e[i].y, e[i].y);

    useful[0].clear(), Solve(n, useful[0]);

    for (int j = 1; j <= cnt; j++)
        used[j] = 0;

    //得到代表元
    sort(b + 1, b + b[0] + 1);
    b[0] = unique(b + 1, b + b[0] + 1) - b - 1;
    //for(int i=1;i<=b[0];i++)cout<<rep[b[i]]<<' '<<b[i]<<'\n';
    auto finid = rep;
    {
        map<ll, vector<ll>> mp;

        for (int i = 1; i <= b[0]; i++)
            mp[rep[b[i]]].push_back(b[i]);

        vector<vector<ll>> S;

        for (auto i : mp)
            if (i.second.size() > 1)
                S.push_back(i.second);

        Solve(1, A, S);
        //cout<<"ANS:"<<ans<<'\n';
    }

    for (int i = 1; i <= B; i++)
        fin[++m] = e[i];

    sort(fin + 1, fin + m + 1, [](Edge x, Edge y) {
        return x.z < y.z;
    });

    for (int i = 1; i <= m; i++) {
        ll x = gf(fin[i].x), y = gf(fin[i].y);

        if (x != y)
            fa[x] = y, ans = (ans + fin[i].z) % mod;
    }

    cout << ans;
}