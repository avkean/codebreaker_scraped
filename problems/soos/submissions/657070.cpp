#include <bits/stdc++.h>
using namespace std;
#define int long long
int fast_expo (long long a, long long p, long long c) { // complexity: O(log P)
    if (p == 0) return 1;
    long long tmp = fast_expo(a,p/2, c);
    if (p % 2 == 0) {
        cout << setprecision(100); return (c + (tmp*tmp % c)) % c;
    }
    else {
        cout << setprecision(100); return (c + (a*tmp*tmp % c)) % c;
    }
}

signed main() {
/*n = int(input())
print(((pow(2, n*(n-1)//2, 998244353)-1)*3)%998244353)*/
    string N; cin >> N;
    // process of getting N%num;
int num = 998244352;
    long long rem = N[0]-'0';
    for (int i = 1; i < size(N); i++) {
        rem*= 10; rem+= N[i]; rem -= '0';
        rem %= num;
    }
int n = rem%num;
long long tmp = (n*(n-1))/2;
tmp %= num;
long long tmp2 = fast_expo(2, tmp, 998244353);
tmp2 -= 1;
tmp2 = (tmp2)%998244353;
tmp2 *= 3;
cout << (tmp2)%998244353;
}
