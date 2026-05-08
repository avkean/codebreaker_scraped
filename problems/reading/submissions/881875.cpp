// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k;
    cin >> n >> k;

    long long ans = 0;

    while(n--){
        long long w, p;
        cin >> w >> p;

        if(p < (k + w - 1) / w) ans++;
    }

    cout << ans;
}