#include <bits/stdc++.h>

using namespace std;

long long fast_expo (long long a, long long p, long long c) { // complexity: O(log P)

    if (p == 0) return 1;

    long long tmp = fast_expo(a,p/2, c);

    if (p % 2 == 0) return (c + (tmp*tmp % c)) % c;

    else return (c + (a*tmp*tmp % c)) % c;

}

int main(){

int t; cin>>t;

while(t--){

long long n; cin>>n;

n--;

long long x=fast_expo(2,n,998244353);

cout<<(x+n)%998244353<<'\n';

}

}