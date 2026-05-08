#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
const int maxP = 1e7 + 5;
bool dbg = true;
unordered_map<int, int> M[maxN];
int find(int x, int l){
    if(M[l][x] == 0) M[l][x] = x;
    if(M[l][x] == x) return x;
    return M[l][x] = find(M[l][x], l);
}
bool same(int x, int y, int l){
    return find(x, l) == find(y, l);
}
void merge(int x, int y, int l){
    x = find(x, l);
    y = find(y, l);
    if(x == y) return;
    M[l][x] = y;
}
main(){
    int N, M;
    cin >> N >> M;
    for(int i=1;i<N;i++) merge(i, i+1, 0);
    for(int i=0;i<M;i++){
        int u, v;
        cin >> u >> v;
        int l = 0;
        int r = M;
        while(r > l){
            int m = (l + r + 1) >> 1;
            if(same(u, v, m)) l = m;
            else r = m - 1;
        }
        merge(u, v, l + 1);
        cout << l + 1 << '\n';
    }
}   