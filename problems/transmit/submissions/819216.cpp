#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define l(a, b, i) for (ll i = a; i < b; i++)
#define rl(a, b, i) for (ll i = a; i >= b; i--)
#define vpair vector<pair<ll, ll>>
#define inf LLONG_MAX
#define ninf LLONG_MIN

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll S, N, L; string M; cin >> S >> M >> N >> L;
    ll cnt = (N + (L + S - 1) / S) * 2 + 1;

    l(0, cnt, i) cout << M;
}

// Worst case: cái chữ ở index i bị corrupted N + ceil(L/S) lần
//             => Mình cần các chữ k bị corrupted là N + ceil(L/S) + 1