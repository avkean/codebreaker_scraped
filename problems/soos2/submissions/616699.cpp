#include <bits/stdc++.h>
using namespace std;
#define int __int128

__int128 fast_expo(__int128 x, __int128 y, __int128 M) {
    if (y == 0) return 1;
    if (y%2 == 1) return (x*fast_expo(x, y-1, M))%M;
    __int128 t = fast_expo(x, y/2, M);
    return (t*t)%M;
}
signed main() {
	/*n = int(input())
print(((pow(2, n*(n-1)//2, 998244353)-1)*3)%998244353)*/
    string N; cin >> N;
    long long m; cin >> m;
    long long p; cin >> p;
    // process of getting N%num;
    if (N == "1" or N == "2" or N == "3" or N == "4") {cout << 0; return 0;}
    int smallest = p-1;
    for (int i = 1; i < pow(p, 0.5)+50000; i++) {
        if (fast_expo(2, i, p) == fast_expo(3, i, p)) {
            smallest = min(smallest, i);
            break;
        }
		if ((p-1)%i == 0) {
			if (fast_expo(2, (p-1)/i, p) == fast_expo(3, (p-1)/i, p)) {
				smallest = min(smallest, (p-1)/i);
			}
		}
    }
    int per_cycle = (p-1)/smallest;
    int count = (m/(p-1))*per_cycle;
	count += (m%(p-1))/smallest;
	int x = m-count;
	int mod = 998244353;
    //now we bash
    cout << (long long)((fast_expo(2, m+1, mod)+fast_expo(2, x, mod)-3+mod)%mod);
	/*int num = 998244352;
    int rem = N[0]-'0';
    for (int i = 1; i < size(N); i++) {
        rem*= 10; rem+= N[i]; rem -= '0';
        rem %= num;
    }
	int n = rem%num;
	int tmp = (n*(n-1))/2;
	tmp %= num;
	int tmp2 = fast_expo(2, tmp, 998244353);
	tmp2 -= 1;
	tmp2 = (tmp2)%998244353;
	tmp2 *= 3;
	cout << (tmp2)%998244353;*/
}