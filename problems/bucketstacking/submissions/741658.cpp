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
int B[maxN], R[maxN];
bool cmp1(int x, int y){
    if(R[x] == R[y]) return B[x] > B[y];
    return R[x] < R[y];
}
bool cmp2(int x, int y){
    if(B[x] == B[y]) return R[x] > R[y];
    return B[x] > B[y];
}
main(){
    int N;
    cin >> N;
    for(int i=0;i<N;i++) cin >> B[i] >> R[i];
    vector<int> G;
    for(int i=0;i<N;i++) G.push_back(i);
    sort(G.begin(), G.end(), cmp1);
    int i = 0;
    multiset<int> M;
    M.insert(INF);
    M.insert(INF);
    vector<int> F;
    int res = 0;
    while(i<N){
        if(i != N-1){
            if(R[G[i]] == R[G[i+1]]){
                M.insert(B[G[i]]);
                M.insert(B[G[i+1]]);
                i += 2;
                res += 2;
            }
            else{
                F.push_back(G[i]);
                i++;
            }
        }
        else{
            F.push_back(G[i]);
            i++;
        }
    }
    sort(F.begin(), F.end(), cmp2);
    int ctr = 0;
    for(int k:F){
        auto it = M.lower_bound(R[k]);
        if(it == M.end()) continue;
        res++;
        M.erase(it);
        M.insert(B[k]);
    }
    cout << res;
}   