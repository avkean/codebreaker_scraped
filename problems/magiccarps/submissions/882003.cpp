#include <algorithm> 
#include <vector> 
#include <iostream> 
using namespace std;

int main () {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N;
    cin >> N;
    
    vector<long long> J(N), E(N);
    for (int i = 0; i < N; i++) cin >> J[i];
    for (int i = 0; i < N; i++) cin >> E[i];
    
    long long maxscore = 0;
    
    for (int i = 0; i < N; i++)
        for (int j = i+1; j < N; j++)
            for (int k = j+1; k < N; k++) {
                long long score = J[i]*(E[j]+E[k]) 
                                + J[j]*(E[i]+E[k]) 
                                + J[k]*(E[i]+E[j]);
                if (score > maxscore) maxscore = score;
            }
    
    cout << maxscore;
}
