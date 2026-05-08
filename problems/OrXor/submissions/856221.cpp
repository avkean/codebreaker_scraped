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
    ll N; cin >> N; vector<ll> vec(N);
    l(0, N, i) cin >> vec[i];

    ll best = inf;
    for (ll i = 0; i < (1LL << N); i++) {
        ll ans = inf;
        ll curans = inf;
        ll prev = inf;
        for (ll j = 0; j < N; j++) {
            ll cur = i & (1LL << j); 
			if (cur) cur = 1;
			else cur = 0;
			
            if (prev == inf) {
                prev = cur;
                curans = vec[j];
            } // xong rui continue

            else {
                if (prev == cur) {
                    //if (curans == inf) curans = vec[j];
                    curans |= vec[j];
                }

                else {
                    if (ans == inf) {
                        ans = curans;
                    }

                    else {
                        ans ^= curans;
                    }

                    curans = vec[j];
                }

                prev = cur;
            }
        }

        if (ans != inf) ans ^= curans;
		else ans = curans;

        best = min(best, ans);
    }

    cout << best;
}