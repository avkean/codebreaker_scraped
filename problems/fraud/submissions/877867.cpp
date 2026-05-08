#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    
    // We need r = X/Y in (L, R) where r > 0
    // Represent bounds as fractions p/q (q > 0)
    // L = max lower bound, R = min upper bound
    // Initially L = 0/1, R = infinity (represented as -1)
    
    // lower bound: r > p/q
    // upper bound: r < p/q
    // Use cross multiplication carefully
    
    // Store L as lo_num/lo_den, R as hi_num/hi_den
    // -1 means no bound
    
    long long lo_n = 0, lo_d = 1; // r > lo_n/lo_d
    long long hi_n = -1, hi_d = 1; // r < hi (no upper bound initially)
    
    bool impossible = false;
    
    for (int i = 0; i < n-1; i++) {
        long long dA = a[i] - a[i+1];
        long long dB = b[i+1] - b[i];
        // Need dA * X > dB * Y, i.e. dA * r > dB
        
        if (dA > 0) {
            // r > dB/dA
            if (dB >= 0) {
                // new lower bound: r > dB/dA
                // compare dB/dA with lo_n/lo_d
                // dB/dA > lo_n/lo_d iff dB*lo_d > lo_n*dA
                if (dB * lo_d > lo_n * dA) {
                    lo_n = dB; lo_d = dA;
                }
            }
            // if dB < 0: r > negative, always ok for r > 0
        } else if (dA < 0) {
            // r < dB/dA, but dA < 0 so flip: dB/dA where dA<0
            // dA*r > dB => r < dB/dA (dividing by negative flips)
            // dB/dA = dB/dA, but dA < 0, so let's write as (-dB)/(-dA)
            long long num = dB, den = dA;
            // r < num/den where den < 0: equivalent to r < (-num)/(-den)
            num = -num; den = -den; // now den > 0
            if (num <= 0) {
                // r < something <= 0, impossible since r > 0
                impossible = true;
                break;
            }
            // new upper bound: r < num/den
            // compare with hi_n/hi_d
            if (hi_n == -1) {
                hi_n = num; hi_d = den;
            } else {
                // take minimum: num/den < hi_n/hi_d iff num*hi_d < hi_n*den
                if (num * hi_d < hi_n * den) {
                    hi_n = num; hi_d = den;
                }
            }
        } else {
            // dA == 0: need 0 > dB*Y, i.e. dB < 0
            if (dB >= 0) {
                impossible = true;
                break;
            }
        }
    }
    
    if (impossible) { cout << "NO\n"; return 0; }
    
    // Check L < R: lo_n/lo_d < hi_n/hi_d
    if (hi_n == -1) {
        // No upper bound, always YES (r can be arbitrarily large)
        cout << "YES\n";
    } else {
        // lo_n/lo_d < hi_n/hi_d ?
        // lo_n * hi_d < hi_n * lo_d ?
        if (lo_n * hi_d < hi_n * lo_d) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    
    return 0;
}