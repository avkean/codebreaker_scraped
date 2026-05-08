#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int p[N], xr[N]; // parent, parity to parent

int find(int x){
    if(p[x] == x) return x;
    int r = find(p[x]);
    xr[x] ^= xr[p[x]];
    return p[x] = r;
}

// w = 0 (same), 1 (different)
void unite(int a, int b, int w){
    int ra = find(a), rb = find(b);
    if(ra == rb) return;
    p[ra] = rb;
    xr[ra] = xr[a] ^ xr[b] ^ w;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,q; cin >> n >> q;
    for(int i=1;i<=n;i++) p[i]=i, xr[i]=0;

    while(q--){
        char t; int a,b;
        cin >> t >> a >> b;

        if(t == 'A') unite(a,b,1); // attract = different
        else if(t == 'R') unite(a,b,0); // repel = same
        else{
            if(find(a) != find(b)) cout << "?\n";
            else cout << ( (xr[a]^xr[b]) ? 'A' : 'R' ) << '\n';
        }
    }
}