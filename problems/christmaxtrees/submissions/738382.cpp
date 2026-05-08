#include <bits/stdc++.h>
#define debug(x) if(1) cout << #x << " is " << x << endl;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
int N, M;
int X[maxN];
int cnt(int k){
    map<int, int> me;
    for(int i=0;i<N;i++) me[X[i]] = 1;
    int ans = 0;
    for(int i=0;i<N;i++){
        int l = X[i] - k;
        int r = X[i] + k;
        if(i != 0){
            l = max(l, X[i-1] + k + 1);
        }
        for(int j=l;j<=r;j++){
            if(!me[j]) ans++;
        }
        if(ans > M) break;
    }
    return ans;
}
main(){
    cin >> N >> M;
    for(int i=0;i<N;i++) cin >> X[i];
    sort(X, X+N);
    int l = 0;
    int r = M;
    while(r > l){
        int m = (l + r) >> 1;
        if(cnt(m) < M) l = m + 1;
        else r = m;
    }
    map<int, int> me;
    for(int i=0;i<N;i++) me[X[i]] = 1;
    vector<int> guys;
    for(int i=0;i<N;i++){
        int s = X[i] - l;
        int e = X[i] + l;
        if(i != 0){
            s = max(s, X[i-1] + l + 1);
        }
        for(int j=s;j<=e;j++){
            if(!me[j]) guys.push_back(j);
        }
    }
    int cur = 0;
    long long ans = 0;
    vector<int> dist;
    for(auto g:guys){
        while(cur != N-1 && abs(X[cur] - g) > abs(X[cur + 1] - g)){
            cur++;
        }
        ans += abs(X[cur] - g);
        dist.push_back(abs(X[cur] - g));
    }
    cout << ans - (((int)guys.size()) - M) * l << '\n';
    int num = M - cnt(l-1);
    for(int i=0;i<guys.size();i++){
        if(dist[i] == l && num > 0){
            num--;
            cout << guys[i] << " ";
        }
        else if(dist[i] < l) cout << guys[i] << " ";
    }
}