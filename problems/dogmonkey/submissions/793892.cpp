#include <bits/stdc++.h>
using namespace std;
long long factorial(long long x) {
    if (x<2) {
        return x;
    }
    return (x*factorial(x-1))%1000000007;
}

int main() {
	long long N, M;
	cin >> N >> M;
    if (abs(N-M)>1) {
        cout << 0;
    }
    else if (N==M) {
        cout << 2*((factorial(N)*factorial(M))%1000000007)%1000000007;
    }
    else {
        cout << (factorial(N)*factorial(M))%1000000007;
    }
}