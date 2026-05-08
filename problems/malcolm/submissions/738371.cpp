#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
const int INF = 1e18;
main(){
    int num[25];
    int N, K;
    cin >> N >> K;
    memset(num, 0, sizeof(num));
    int L[N];
    for(int i=0;i<N;i++){
        string s;
        cin >> s;
        L[i] = s.length();
    }
    int ans = 0;
    for(int i=0;i<N;i++){
        if(i > K) num[L[i-K-1]]--;
        ans += num[L[i]];
        num[L[i]]++;
    }
    cout << ans;
}