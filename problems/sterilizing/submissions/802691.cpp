#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;

typedef long long ll;

ll t[4*MAXN];
int lz[4*MAXN], c[MAXN];

int n, q, k;

void build(int tx, int tl, int tr){
    if(tl == tr){
        t[tx] = c[tl];
    }else{
        int tm = (tl+tr)/2;
        build(tx*2, tl, tm);
        build(tx*2+1, tm+1, tr);
        t[tx] = t[tx*2] + t[tx*2+1];
    }
}

void adjust(int tx, int tl, int tr, int x, int v){
    if(tl == tr){
        t[tx] = v;
    } else{
        int tm = (tl+tr)/2;
        if(x <= tm) adjust(tx*2, tl, tm, x, v);
        else adjust(tx*2+1, tm+1, tr, x, v);
        t[tx] = t[tx*2] + t[tx*2+1];
    }
}

void spray(int tx, int tl, int tr, int l, int r){
    if(l > tr || r < tl) return;
    if(!t[tx]) return;
    if(tl == tr){
        t[tx] /= k;
    }else{
        int tm = (tl+tr)/2;
        spray(tx*2, tl, tm, l, r);
        spray(tx*2+1, tm+1, tr, l, r);
        t[tx] = t[tx*2] + t[tx*2+1];
    }
}

ll query(int tx, int tl, int tr, int l, int r){
    if(l > tr || r < tl) return 0;
    if(l <= tl && r >= tr){
        return t[tx];
    }
    else{
        int tm = (tl+tr)/2;
        return query(tx*2, tl, tm, l, r) + query(tx*2+1, tm+1, tr, l, r);
    }
}

signed main(){
    cin.tie(0); ios_base::sync_with_stdio(0);
    cin >> n >> q >> k;
    for(int i=0; i<n; i++){
        cin >> c[i];
    }
    build(1, 0, n-1);
    while(q--){
        int s, t, u;
        cin >> s >> t >> u;
        t--; u--;
        if(s == 1){
            u++;
            adjust(1, 0, n-1, t, u);
        }else if(s==2){
            if(k != 1){
                spray(1, 0, n-1, t, u);
            }
        }else{
            cout << query(1, 0, n-1, t, u) << '\n';
        }
    }
    return 0;
}