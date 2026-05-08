#include <bits/stdc++.h> 
using namespace std; 
#define int long long
const int maxN = 60; 
int n, m; 
int a[maxN + 5]; 
map<int, int> mpX[2], mpY[2]; 

int mod(int x, int y){ 
    if(x < 0) x += m; 
    return x % y; 
}

void dfsX(int lst, int idx, int sum){ 
    if(idx > n/2){ 
        // cerr << "dfs x Found sum " << sum << endl; 
        if(lst == n/2) mpX[1][sum]++; 
        else if(lst != n/2) mpX[0][sum]++; 
        return; 
    } 

    dfsX(lst, idx + 1, sum); 
    dfsX(max(lst, idx), idx + 2, (sum + a[idx])%m); 
}

void dfsY(int lst, int idx, int sum){ 
    if(idx > n){ 
        // cerr << "dfs y Found sum " << sum << endl; 
        if(lst == n/2 + 1) mpY[1][sum]++; 
        else if(lst != n/2 + 1) mpY[0][sum]++; 
        return; 
    } 

    dfsY(lst, idx + 1, sum); 
    dfsY(min(lst, idx), idx + 2, (sum + a[idx])%m ); 
}
signed main(){ 
    ios_base::sync_with_stdio(false); 
    cin.tie(0); 
    cout.tie(0); 

    cin >> n >> m; 
    for(int i = 1; i <= n; ++i){ 
        cin >> a[i]; 
    }
    if(n == 1){ 
        cout << 1 + ((a[1] % m == 0) ? 1 : 0) << '\n'; 
        return 0; 
    }
    dfsX(-1, 1, 0); 
    dfsY(n + 1, n/2 + 1, 0); 
    
    int ans = 0; 
    for(auto [k, v] : mpX[0]){ 
        // cerr << "mpX_0 " << k << ": " << v << endl; 
        // cerr << mpY[1][(m - k + m)%m] << endl; 
        ans += v*mpY[1][(m - k + m)%m] + v*mpY[0][(m - k + m)%m]; 
    } 
    for(auto [k, v] : mpX[1]){ 
        // cerr << "mpX_1 " << k << ": " << v << endl;
        // cerr << mpY[0][(m - k + m)%m] << endl; 
        ans += v*mpY[0][(m - k + m)%m]; 
    }
    cout << ans << '\n'; 
}
