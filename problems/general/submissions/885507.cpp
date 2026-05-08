#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 102345678902345678

int p[100005], r[100005], s[100005];

void init(int n) {
    for (int i = 1; i <= n; i++) {
        p[i] = i;
    }
}

int f(int n) {
    if (p[n] == n) {
        return n;
    }
    else {
        return p[n] = f(p[n]);
    }
}

int un(int a, int b) {
    a = f(a);
    b = f(b);
    if (a == b) return -1;
    if (s[a] > s[b]) swap(a,b);
    p[a] = b;
    return b;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;
    init(n);

    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }

    int a, b;
    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        cout << un(a,b) << endl;
    }
}
