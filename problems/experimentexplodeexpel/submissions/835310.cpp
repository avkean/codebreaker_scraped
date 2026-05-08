#include <bits/stdc++.h>
using namespace std;
int modBigNumber(const string &n, int m) {
    int rem=0;
    for (char c:n) rem=(rem*10+(c-'0'))%m;
    return rem;
}

int main() {
    string n;
    int T;
    cin >> n >> T;
    vector<int> M(T);
    for (int i=0;i<T;++i) cin >> M[i];
    for (int i=0;i<T;++i) cout << modBigNumber(n, M[i]) << "\n";
}
