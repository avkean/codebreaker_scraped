#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, t, p;
    cin >> n >> t >> p;
    
    vector<vector<int>> solved(n, vector<int>(t));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < t; j++)
            cin >> solved[i][j];
    
    // task points = number who didn't solve it
    vector<int> pts(t);
    for (int j = 0; j < t; j++) {
        int cnt = 0;
        for (int i = 0; i < n; i++) cnt += solved[i][j];
        pts[j] = n - cnt;
    }
    
    // compute score and tasks solved for each contestant
    vector<long long> score(n);
    vector<int> numSolved(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < t; j++)
            if (solved[i][j]) {
                score[i] += pts[j];
                numSolved[i]++;
            }
    
    long long philipScore = score[p-1];
    int philipSolved = numSolved[p-1];
    
    // rank: count how many rank strictly ahead of Philip
    int rank = 1;
    for (int i = 0; i < n; i++) {
        if (i == p-1) continue;
        // ranks ahead if: higher score, OR same score + more solved, OR same score + same solved + lower ID
        if (score[i] > philipScore) rank++;
        else if (score[i] == philipScore && numSolved[i] > philipSolved) rank++;
        else if (score[i] == philipScore && numSolved[i] == philipSolved && (i+1) < p) rank++;
    }
    
    cout << philipScore << " " << rank << "\n";
}