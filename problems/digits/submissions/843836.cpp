#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll> tree,pw,len;
int sz;
ll mod;

void update(int i, int val) {
    i += sz;
    tree[i] = val % mod;
    i /= 2;
    while (i) {
        tree[i] = (tree[2 * i] * pw[len[2 * i + 1]] + tree[2 * i + 1]) % mod;
        i /= 2;
    }
}

ll query(int a, int b) {
    a += sz;
    b += sz;
    ll l = 0, r = 0;
    int szz = 0;
    while (a <= b) {
        if (a & 1) {
            l = (l * pw[len[a]] + tree[a]) % mod;
            a++;
        }
        if (!(b & 1)) {
            r = (tree[b] * pw[szz] + r) % mod;
            szz += len[b];
            b--;
        }
        a /= 2;
        b /= 2;
    }
    return (l * pw[szz] + r) % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
	string s;
    cin >> n >> mod >> s;
    int LG = 0;
    while ((1 << LG) < n) LG++;
    sz = 1 << LG;
    tree.assign(sz * 2, 0);
    pw.assign(sz + 5, 1);
    len.assign(sz * 2, 0);
    for (int i = sz; i < 2 * sz; i++)
        len[i] = (i - sz < n);
    for (int i = sz - 1; i >= 1; i--)
        len[i] = len[2 * i] + len[2 * i + 1];
    for (int i = 1; i < pw.size(); i++)
        pw[i] = (pw[i - 1] * 10) % mod;
    for (int i = 0; i < n; i++)
        update(i, s[i] - '0');
    int q;
    cin >> q;
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r;
            cin >> l >> r;
            cout << query(l - 1, r - 1) << '\n';
        } else {
            int i, x;
            cin >> i >> x;
            update(--i, x);
        }
    }
}