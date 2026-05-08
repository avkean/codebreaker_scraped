#include "flappyrabbit.h"
#include <bits/stdc++.h>
using namespace std;
#define ll long long
vector <ll> a, b;
ll n;
const ll zero = 0;
void init(vector<int> A, vector<int> B) {
    n = A.size();
    a.resize(n, 0);
    b.resize(n, 0);
    ll temp = 0;
    for (ll i = 0; i < n; i++) {
        ll skibidi = A[i];
        temp = max(temp, skibidi);
        a[i] = temp;
    }
    temp = LLONG_MAX;
    for (ll i = n - 1; i >= 0; i--) {
        ll skibidi = B[i];
        temp = min(temp, skibidi);
        b[i] = temp;
    }
}

int min_fuel(int L, int R) {
    return max(a[R] - b[L], zero);
}
