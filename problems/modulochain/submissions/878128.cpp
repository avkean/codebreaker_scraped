#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if
#define MOD 1000000007

signed main() {
	int n, temp, sum=0, neg;
    cin >> n;
    
    deque <int> Deq(n);
    for (int i=0; i<n; i++){
        cin >> temp;
        temp %= MOD;
        sum += temp; sum %= MOD;
        Deq[i] = temp;
    }

    neg = (Deq.front()%MOD - (sum-Deq.front())%MOD)%MOD;
    if (neg<0){
        neg = MOD + neg;
    }

    cout << sum << " " << (Deq.front()*Deq.back())%MOD << " " << neg;
}
