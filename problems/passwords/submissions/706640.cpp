#include <bits/stdc++.h>
using namespace std;

struct UnionFind {
    vector<int> parent, size;
    UnionFind(int n) : parent(n), size(n,1) {
        for(int i=0; i<n; i++) parent[i]=i;
    }
    int find(int x) {
        if(parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if(a != b) {
            if(size[a] < size[b]) swap(a,b);
            parent[b] = a;
            size[a] += size[b];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> passwords(n);
    for(int i=0; i<n; i++) cin >> passwords[i];

    UnionFind uf(n);
    vector<vector<int>> letter_groups(26);

    for(int i=0; i<n; i++) {
        bool seen[26] = {false};
        for(char c : passwords[i]) {
            seen[c - 'a'] = true;
        }
        for(int c=0; c<26; c++) {
            if(seen[c]) {
                letter_groups[c].push_back(i);
            }
        }
    }

    for(int c=0; c<26; c++) {
        auto &group = letter_groups[c];
        for(size_t j=1; j<group.size(); j++) {
            uf.unite(group[0], group[j]);
        }
    }

    unordered_set<int> components;
    for(int i=0; i<n; i++) {
        components.insert(uf.find(i));
    }

    cout << (int)components.size() << "\n";
    return 0;
}
