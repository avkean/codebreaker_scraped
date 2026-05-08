#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 102345678902345678

set<int> primes;
int preorder[1000005];
bool visited[1000005] = {};

int counter = 0;
void dfs(int x) {
    preorder[x] = counter++;
    visited[x] = true;
    for (int i: primes) {
        if (x * i > 1000000) break;
        if (!visited[x * i]) {
            dfs(x * i);
        }
    }
}

bool comp(int a, int b) {
    return preorder[a] < preorder[b];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);


    for (int i = 2; i <= 1000000; i++) {
        primes.insert(i);
    }

    for (int i = 2; i <= 1000; i++) {
        if (primes.find(i) != primes.end()) {
            for (int j = i * i; j <= 1000000; j += i) {
                primes.erase(j);
            }
        }
    }

    dfs(1);

    int n;
    cin >> n;

    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    sort(a,a+n,comp);
    for (int i: a) {
        cout << i << endl;
    }
    return 0;
}
