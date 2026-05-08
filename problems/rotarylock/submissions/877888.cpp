#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const int MAXN = 1000001;
ull bit[MAXN];
int n;

void update(int i, ull v) {
    for (; i <= n; i += i & -i)
        bit[i] += v;
}

ull query(int i) {
    ull s = 0;
    for (; i > 0; i -= i & -i)
        s += bit[i];
    return s;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int q, k;
    cin >> n >> q >> k;
    ull mask = (k == 64) ? ~0ULL : (1ULL << k) - 1;
    
    while (q--) {
        int type; cin >> type;
        if (type == 0) {
            int d; ull s; cin >> d >> s;
            update(d, s);
        } else {
            int d; cin >> d;
            cout << (query(d) & mask) << "\n";
        }
    }
}