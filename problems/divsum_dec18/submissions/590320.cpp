#include <cstdio>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

typedef long long ll;

const int MAXN = 1e6;

ll a[MAXN];

int main() {
    ll n, q;
    scanf("%lld%lld", &n, &q);
    
    for (ll i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
    }

    vector<ll> t(q);
    for (ll i = 0; i < q; i++) {
        scanf("%lld", &t[i]);
    }

    vector<ll> results(q);
    unordered_map<ll, ll> cache; // Cache results for repeated queries
    
    for (ll i = 0; i < q; i++) {
        ll T = t[i];
        if (cache.count(T)) {
            results[i] = cache[T];
            continue;
        }

        ll max_sum = 0, current_sum = 0;

        // Directly compute only indices divisible by T
        for (ll j = T - 1; j < n; j += T) {
            current_sum += a[j];
            if (current_sum < 0) current_sum = 0;
            max_sum = max(max_sum, current_sum);
        }

        results[i] = max_sum;
        cache[T] = max_sum; // Cache this result
    }

    for (ll i = 0; i < q; i++) {
        printf("%lld\n", results[i]);
    }

    return 0;
}
