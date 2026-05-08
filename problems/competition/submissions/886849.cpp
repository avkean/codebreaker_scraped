// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,a,b, total=0; cin>>n>>a>>b;
    vector<int> bio(n), phys(n), oppor(n);
    for(int i=0; i<n; i++){
        cin>>phys[i];
    }
    for(int i=0; i<n; i++){
        cin>>bio[i];
        total+=bio[i];
        oppor[i] = phys[i] - bio[i];
    }
    sort(oppor.begin(), oppor.end());
    for(int i=0; i<a; i++){
        total+=oppor.back();
        oppor.pop_back();
    }
    cout<<total;
}