#pragma GCC optimize("O3,inline,unroll-loops")
#include <bits/stdc++.h>
using namespace std;

inline int readInt() {
    int x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar_unlocked();
    }
    return x;
}

struct Node {
    int a, b;
};

int main() {
    int n = readInt();
    vector<Node> st;

    for (int i = 0; i < n; ++i) {
        int x = readInt();
        int y = readInt();
        int a = y - x;
        int b = y + x;

        if (!st.empty() && st.back().b >= b) {
            continue; // covered by some node on the left
        }

        while (!st.empty() && st.back().a <= a) {
            st.pop_back(); // current covers these from the right
        }

        st.push_back({a, b});
    }

    cout << st.size() << '\n';
}