#include <bits/stdc++.h>
using namespace std;

#define int long long

int32_t main() {
    int N, D;
    cin >> N >> D;
    int arr[N];
    for (int i = 0; i < N; i++){
        cin >> arr[i];
    }
    sort(arr, arr+N);
    reverse(arr, arr+N);
    int cnt = 0;
    for (int i = 0; i < D; i++){
        cnt = cnt + arr[i];
    }
    cout << cnt;
}