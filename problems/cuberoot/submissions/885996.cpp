// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
#include <cmath>
using namespace std;

int main() {
	long long n; cin >> n;
    vector<long long> a(n);
    for(int i = 0; i < n; i++){
        cin>>a[i];
    }
    for(int i = 0; i < n;i++){
        cout << cbrt(a[i]) << " ";
    }
}
