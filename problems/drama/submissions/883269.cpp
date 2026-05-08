// Source: https://usaco.guide/general/io

#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int main() {
	int n, q; cin >> n >> q;
    int arr[n];

    for (int i = 0; i < n; i++){
        cin >> arr[i];
    } 

    sort(arr, arr+n);

    for (int i = 0; i < q; i++){
        int x; cin >> x;

        auto L = lower_bound(arr, arr+n, x) - arr;

        cout << L << '\n';
    }
}
