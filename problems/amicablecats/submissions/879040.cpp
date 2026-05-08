#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll sumDivisors(ll n) {
    if (n == 1) return 0;
    ll sum = 1; // 1 is always a proper divisor
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    return sum;
}

int main() {
    ll n;
    cin >> n;
    
    ll m = sumDivisors(n);
    
    if (m != n && sumDivisors(m) == n) {
        cout << m << '\n';
    } else {
        cout << -1 << '\n';
    }
}