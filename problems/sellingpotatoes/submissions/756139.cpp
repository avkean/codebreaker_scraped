#include <bits/stdc++.h>
using namespace std;
#define ll long long

const ll KEY = 314159;

bool comp(ll a, ll b){
    return llabs(a - KEY) < llabs(b - KEY);
}

int main() {
    ll N, M;
    cin >> N >> M;

    vector<ll> A(N);
    for (int i = 0; i < N; i++){
        cin >> A[i];
    }

    sort(A.begin(), A.end(), comp);

    ll total = 0;
    for (int i = 0; i < N; i++){
        M -= llabs(KEY - A[i]);
        if (M < 0) break;
        total++;
    }

    cout << total;
}
