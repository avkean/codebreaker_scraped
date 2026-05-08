#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 102345678902345678

int components, p[100005], r[100005], s[100005];
int largestComp = 1;

void init(int n) {
    for (int i = 1; i <= n; i++) {
        p[i] = i;
        r[i] = 1;
        s[i] = 1;
    }
    components = n;
}

int f(int x) {
    if (p[x] == x) return x;
    else return p[x] = f(p[x]);
}

void onion(int a, int b) {
    a = f(a);
    b = f(b);
    if (a == b) return;
    if (r[a] > r[b]) swap(a,b);
    p[a] = b;
    if (r[a] == r[b]) r[b]++;
    components--;
    s[b] = s[a] + s[b];
    largestComp = max(largestComp, s[b]);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m, a, b;
    cin >> n >> m;
    init(n);

    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        onion(a,b);
        cout << components << " " << largestComp << endl;
    }
}
