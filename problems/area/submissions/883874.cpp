#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, area = 0, a, b;
    cin >> N;
    for (int i = 0; i < N; i++){
        cin >> a >> b;
        area += (a*b);
    }
    cout << area;
}