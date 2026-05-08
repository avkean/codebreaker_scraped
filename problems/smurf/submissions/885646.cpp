#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    deque<int> dq;
    bool rev = false;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        if (!rev) dq.push_back(x);
        else dq.push_front(x);

        rev = !rev;
    }
    if (!rev) {
        for (int x : dq) cout << x << " ";
    }
	else {
		reverse(dq.begin(), dq.end());
        for (int x : dq) cout << x << " ";
    }

    return 0;
}