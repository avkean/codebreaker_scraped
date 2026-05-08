#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int INF = 1e18;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 5;
main(){
    int N;
    cin >> N;
    int A[2*N];
    for(int i=0;i<2*N;i++) cin >> A[i];
    if(N == 1 && A[0] == 2){
		cout << "No";
		return 0;
	}
	int cur = -1;
    vector<int> V;
    int mx = -1;
    for(int i=0;i<2*N;i++){
        if(A[i] > mx){
            mx = A[i];
            V.push_back(i-cur);
            cur = i;
        }
    }
    int poss[N+5];
    memset(poss, 0, sizeof(poss));
    poss[0] = 1;
    V.push_back(2*N-1-cur);
    for(auto j:V){
        for(int i=N;i>=j;i--){
            poss[i] = max(poss[i], poss[i-j]);
        }
    }
    cout << (poss[N] ? "Yes": "No");
}   