#include<bits/stdc++.h>
using namespace std;
#define ll long long


int main(){
    int r,c;
    cin >> r >> c;
    vector<vector<ll>> a(r+5, vector<ll>(c+5,0LL));
    a[1][1] = 1;
    for(int i = 2; i <= r; i ++){
        for(int j = 1; j <= c; j++){
            a[i][j] = a[i-1][j] + a[i-1][j-1];
        }
    }
    cout << a[r][c];
}