#include <bits/stdc++.h>
using namespace std;

long long exponentiation(long long x, long long n, long long m);

int main() {
    long count;
    cin >> count;
    vector<long> ex(count);
    for (long i = 0; i < count; i++)
    {
        long a, b,c;
        cin >> a >> b >> c;
        ex[i] = exponentiation(a, b, c);
    }
    for (long i = 0; i < count; i++)
    {
        cout << ex[i] << '\n';
    }
}
long long exponentiation(long long x, long long n, long long m) 
{
long long v = 1;
while (n > 0) { // let the current iteration be i (0-indexed)
if (n & 1) v = (v * x) % m; // if i-th bit is 1, multiply x^(2^i)
x = (x * x) % m; // calculate x^(2^(i+1)) for the next iteration
n >>= 1;
}
return v;
}