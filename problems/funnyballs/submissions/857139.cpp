#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(dd) cout << #x << " is " << x << endl;
using namespace std;
const int maxN = 1e5 + 5;
const int INF = 1e18;
bool dd = 1;
void q(){
    cout << "NO\n";
    exit(0);
}
main(){
    int N, K;
    cin >> N >> K;
    pair<int, int> H[N];
    for(int i=0;i<N;i++){
        cin >> H[i].first;
        H[i].second = i;
    }
    sort(H, H+N);
    vector<int> V;
    int sm = 0;
    for(int i=N-1;i>=N-K;i--){
        sm += H[i].first;
        V.push_back(H[i].second);
    }
    sort(V.begin(), V.end());
    int k = V.size();
    int cur = 0;
    set<int> S;
    cout << sm << '\n';
    while(true){
        cout << V[cur]  + 1 << " ";
        int ncur;
        if(cur == k /2) break;
        if(cur < k/2) ncur = k - 1 - cur;
        else ncur = k - cur;
        if(ncur == cur) break;
        cur = ncur;
    }
}   