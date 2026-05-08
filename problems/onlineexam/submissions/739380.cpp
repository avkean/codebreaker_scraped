#include "onlineexam.h"

#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0, _n = n; i < _n; i++)
#define pb push_back
typedef vector <int> vi;
typedef vector <vi> vii;

vii A[15];

void gA(int m) {
    if (m == 0) {
        A[0] = {{1}};
        return ;
    }
    vii &L = A[m - 1], &R = A[m];
    forn(i, L.size()) {
        vi t;
        forn(j, L[i].size()) t.pb(L[i][j]);
        forn(j, L[i].size()) t.pb(-L[i][j]);
        forn(j, L.size()) t.pb(i == j);
        R.pb(t);
    }
    forn(i, L.size()) {
        vi t;
        forn(j, L[i].size()) t.pb(L[i][j]);
        forn(j, L[i].size()) t.pb(L[i][j]);
        forn(j, L.size()) t.pb(0);
        R.pb(t);
    }
}

vi operator + (vi x, vi y) {
    x.insert(x.end(), y.begin(), y.end());
    return x;
}

vi dA(int m, vi r) {
    if (m == 0) {
        return r;
    }
    int l = A[m - 1].size();
    vi x, y, z;
    for (int i = 0; i < l; i++) {
        z.pb(((r[i] + r[l + i]) % 2 + 2) % 2);
        x.pb((r[l + i] + (r[i] - z[i])) / 2);
        y.pb((r[l + i] - (r[i] - z[i])) / 2);
    }
    return dA(m - 1, x) + dA(m - 1, y) + z;
}

vii B[15];

void gB(int m) {
    if (m == 1) {
        B[1] = {{1}, {0}};
        return ;
    }
    vii &L = B[m - 1], &V = A[m - 1], &R = B[m];
    forn(i, L.size()) {
        vi t;
        forn(j, L[i].size()) t.pb(L[i][j]);
        forn(j, V[i].size()) t.pb(V[i][j] == 1);
        R.pb(t);
    }
    forn(i, L.size()) {
        vi t;
        forn(j, L[i].size()) t.pb(L[i][j]);
        forn(j, V[i].size()) t.pb(V[i][j] == -1);
        R.pb(t);
    }
}

vi dB(int m, vi r) {
    if (m == 1) {
        return {r[0]};
    }
    int l = B[m - 1].size();
    vi x, y;
    for (int i = 0; i < l; i++) {
        x.pb(r[i] - r[l + i]);
    }
    x = dA(m - 1, x);
    for (int i = 0; i < l; i++) {
        int t = r[i];
        for (int j = 0; j < (int)x.size(); j++) {
            t -= x[j] * (A[m - 1][i][j] == 1);
        }
        y.pb(t);
    }
    y = dB(m - 1, y);
    return y + x;
}

int n;
double K;

int _query(vi A) {
    string S;
    for (int i = 0; i < n; i++)
        S += "YN"[A[i]];
    for (int i = n; i < 4096; i++)
        S += "Y";
    return query(S);
}

int popcnt(vi x) {
    int c = 0;
    for (auto i : x) c += i;
    return c;
}

string weight = "00100100100000001000001000000010000010000000000000100000000000000001001001001001001011001011101011101011101010101010101010101000111010111010001000101000110010011010001000100010100010001000001100100010000010001000000100100010000000001000100000000010000001001000100000000011001000000000100010000000001000100000000000011010010010010010100000100000101000001000001010000010000010000100100100100000001000001000000010000010000000100000100000000001001000000000000010000000000000100000000000001000000000010010000000000000100000000000001";

string exam(int _n) {
    n = 600;
    for (int i = 0; i < 11; i++) gA(i);
    for (int i = 1; i < 11; i++) gB(i);
    int c = 1;
    while (B[c][0].size() < n) c++;

    vi ret;
    ret.clear();
    for (int i = 0; i < B[c].size(); i++) {
        ret.pb(_query(B[c][i]));
    }
    int lst = ret.back();
    for (int i = 0; i < B[c].size(); i++) {
        ret[i] = (ret[i] - lst + popcnt(B[c][i])) / 2;
    }

    string S;
    vi ans = dB(c, ret);
    for (int i = 0; i < n; i++)
        S += "YN"[ans[i]];
    for (int i = n; i < _n; i++) {
int x = 0;
for (int j = 0; j < (int)weight.size(); j++)
x += weight[j]*(S[i-j-1]=='Y');
S += "NY"[x%2];
}
        

    return S;
}
