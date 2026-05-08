#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
    int n; cin >> n;
    int jp[n], e[n];
    for (int i=0; i<n; i++) cin >> jp[i];
    for (int i=0; i<n; i++) cin >> e[i];
    int sum;
    priority_queue<int> pq;
    for (int i=0; i<n-2; i++){
        for (int j=i+1; j<n-1; j++){
            for (int k=j+1; k<n; k++){
                sum = jp[i]*(e[j]+e[k]);
                sum += jp[j]*(e[k]+e[i]);
                sum += jp[k]*(e[i]+e[j]);
                pq.push(sum); 
            }
        }
    }
    cout << pq.top();
}