#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct DSU{
    vector<int> p;
    
    vector<ll> uncount;
    vector<ll> sum;

    DSU(int n, vector<ll>& x){
        p.assign(n,0);
        iota(p.begin(), p.end(), 0);
        uncount.assign(n,0);
        sum = x;
    }

    int find_parent(int i){
        return (p[i] == i)? i: p[i] = find_parent(p[i]);
    }

    int merge(int i, int j, ll val){
        i = find_parent(i), j = find_parent(j);
        if(i == j){
            if(sum[i] >= val) return 1;

            uncount[i]++;
            return 0;
        }

        p[i] = j;
        sum[j] += sum[i];
        uncount[j] += uncount[i];

        if(sum[j] >= val) {
            int ret = uncount[j];
            uncount[j] = 0;
            return ret + 1;
        }
        else{
            uncount[j]++;
        }
        return 0;
    }
};

int main(){
    int n,m;
    
    vector<tuple<int,int,int> > edgelist;

    cin >> n >> m;
    vector<ll> x(n);
    for(auto&i:x) cin >> i;
    DSU dsu(n, x);

    while(m--){
        int u,v,val;
        cin >> u >> v >> val;
        u--,v--;
        edgelist.emplace_back(val,u,v);
    }
    sort(edgelist.begin(), edgelist.end());
    ll ans = 0;
    for(auto&[val,u,v]:edgelist){
        ans += dsu.merge(u,v,val);
    }
    cout << edgelist.size() - ans << "\n";
}