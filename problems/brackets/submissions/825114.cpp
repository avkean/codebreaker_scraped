#include <bits/stdc++.h>

using namespace std;

const int mxN=1e5;

long long n, arr[mxN];

priority_queue<long long, vector<long long>, greater<long long >> pq1;
priority_queue<long long> pq2;

string s;

void solve(){
    cin >> n >> s;
    for(int i=0;i<n;++i) cin >> arr[i];
    long long ans=0,a,b,curr=0;
    for(int i=0;i<n;++i){
        if(s[i] == '('){
            pq2.push(arr[i]);
            continue;
        }
        a = LLONG_MIN, b = LLONG_MIN;
        if(pq2.size()){
            a = pq2.top() + arr[i];
        }
        if(pq1.size()){
            b = arr[i] - pq1.top();
        }
        long long best = max({a,b,0LL});
        if(best == a){
            pq2.pop();
            curr += a;
            pq1.push(arr[i]);
        }
        else if(best == b){
            curr += b;
            pq1.pop();
            pq1.push(arr[i]);            
        }
        ans = max(ans, curr);
        
    }
    cout << ans;
}


int main() {
    solve();
    

    return 0;
}