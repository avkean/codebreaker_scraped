#include <bits/stdc++.h>

using namespace std;

const int mxN=4e6;

long long n,k,arr[mxN+2], ans[mxN+2];
deque<long long> dq;

void solve(){
    cin >> n >> k;
 
 
    for(int i=1;i<=n;++i) cin >> arr[i];

    
    dq.push_front(0);
    for(int i=1;i<=n;++i){
        // need to make sure dq[0] >= i - k
        while(dq.size()&&dq.front() < i - k){
            dq.pop_front();
        }
        
        ans[i] = ans[dq.front()] + arr[i];
        while(dq.size()&&ans[dq.back()] >= ans[i]){
            dq.pop_back();
        }
        dq.push_back(i);
        
        
        
        
        
    }
    long long mn=LLONG_MAX;
    for(int i=0;i<k;++i) mn = min(mn, ans[n-i]);
    
    cout << mn;
    
    
}

int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();

    return 0;
}