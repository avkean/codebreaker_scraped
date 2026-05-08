#include <bits/stdc++.h>
using namespace std;
int block;
bool cmp(pair<pair<int,int>,int>a, pair<pair<int,int>,int>b){
    if (a.first.first/block != b.first.first/block) return a.first.first < b.first.first;
    return a.first.second < b.first.second;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N; cin >> N;
    block = (int)sqrt(N);
    int maxA = 0;
    int A[N]; for(int i = 0; i < N; i++) cin >> A[i], maxA = max(maxA, A[i]);
    int Q; cin >> Q;
    vector<pair<pair<int,int>,int>> queries;
    for(int i = 0; i < Q; i++){
        pair<pair<int,int>,int> q = {{0,0},i};
        cin >> q.first.first >> q.first.second;
        q.first.first--;
        q.first.second--;
        queries.push_back(q);
    }
    sort(queries.begin(), queries.end(), cmp);
    int ans[Q] = {0}, tans = 0;
    int V[maxA+1] = {0};
    int mo_l = 0, mo_r = -1;
    for(int i = 0; i < Q; i++){
        int l = queries[i].first.first;
        int r = queries[i].first.second;
        while (mo_l < l) {V[A[mo_l]]--;if (V[A[mo_l]] == 0){tans--;} mo_l++;}
        while (mo_l > l) {mo_l--; V[A[mo_l]]++;if (V[A[mo_l]] == 1){tans++;}}
        while (mo_r < r) {mo_r++; V[A[mo_r]]++;if (V[A[mo_r]] == 1){tans++;}}
        while (mo_r > r) {V[A[mo_r]]--;if (V[A[mo_r]] == 0){tans--;} mo_r--;}
        ans[queries[i].second] = tans;
    }
    for(int i = 0; i < Q; i++) cout << ans[i] << '\n';
}
