#include <bits/stdc++.h>
using namespace std;

int main(void) {
    int N,Q;
    cin >> N >> Q;
    vector<int> v1(N,0),v2(Q,0);
    unordered_multiset<int> ms;
    for (int i=0; i<N; i++) {
        cin >> v1[i];
    }
    for (int i=0; i<Q; i++) {
        cin >> v2[i];
        ms.insert(v2[i]);
    }
    for (int i=0; i<N; i++) {
        if (ms.find(v1[i]) == ms.end()) {
            cout << v1[i] << ' ';
        }
    }
    for (int i=0; i<Q; i++) {
        if (ms.count(v2[i]) > 1) {
            ms.erase(ms.find(v2[i]));
        }
        else if (ms.count(v2[i]) == 1) {
            cout << v2[i] << ' ';
        }
        }
	return 0;
}