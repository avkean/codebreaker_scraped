#include <iostream>

using namespace std;

typedef long long ll;

// Check if a starting value k is enough to reach height m
bool can_reach(ll k, ll m, ll d) {
    ll total = k;
    ll current_step = k;
    ll divisor = d;
    
    // Continue adding distance until the daily climb becomes 0
    while (current_step > 0) {
        current_step /= divisor;
        total += current_step;
        
        if (total >= m) return true; // Early exit
        
        divisor++; // The divisor increases every day: d, d+1, d+2...
        
        // Safety check to prevent overflow of divisor if k is very large
        // (though current_step will hit 0 long before this)
        if (divisor > 1e16) break; 
    }
    
    return total >= m;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll m, d;
    if (!(cin >> m >> d)) return 0;

    ll low = 1, high = m;
    ll ans = m;

    while (low <= high) {
        ll mid = low + (high - low) / 2;
        if (can_reach(mid, m, d)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << ans << endl;

    return 0;
}
