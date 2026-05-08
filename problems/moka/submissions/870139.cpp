#include <bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    vector<int> degree(N + 1, 0);
    
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        degree[a]++;
        degree[b]++;
    }
    
    int maxF = 0;
    for (int i = 1; i <= N; i++) {
        maxF = max(maxF, degree[i]);
    }
    
    cout << maxF;
    
    return 0;
}