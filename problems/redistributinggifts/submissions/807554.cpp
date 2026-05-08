//read edi
//similar https://atcoder.jp/contests/dp/tasks/dp_o

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 20;

ll N,Q;
ll tmp[maxn],a[maxn];
ll dp[1ll<<maxn][maxn],ans[1ll<<maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++) cin >> tmp[j];
        for(int j=0;j<N;j++){
            tmp[j]--;
            a[i] |= (1ll<<tmp[j]);
            if(tmp[j]==i) break;
        }
    }

    ans[0] = 1;
	for (int k = 0; k < N; ++k)
		dp[1 << k][k] = 1;
	for (int i = 0; i < N; ++i) {
		for (int mask = 1 << i; mask < 1 << (i + 1); ++mask) {
			for (int last = 0; last <= i; ++last)
				if (mask & (1 << last)) {
					for (int k = 0; k < i; ++k) // case 1, extend the cycle
						if (!(mask & (1 << k)))
							if (a[last] & (1 << k))
								dp[mask|(1 << k)][k] += dp[mask][last];
					if (a[last] & (1 << i)) // case 2, complete the cycle
						ans[mask] += dp[mask][last];
				}
			for (int k = i + 1; k < N; ++k) // start a new cycle
				dp[mask|(1 << k)][k] += ans[mask];
		}
	}

    cin >> Q;
    while(Q--){
        string S;cin >> S;
        ll mask = 0;
        for(int i=0;i<N;i++) if(S[i]=='H') mask |= (1ll<<i);
        ll qans = ans[mask];
        mask = 0;
        for(int i=0;i<N;i++) if(S[i]=='G') mask |= (1ll<<i);
        cout << qans*ans[mask] << '\n';
    }
}