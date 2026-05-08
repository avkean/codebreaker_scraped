#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m, q;
int logN;

vector<vector<int>> adjList;

vector<vector<int>> up;
vector<int> depth;

vector<int> parent;

void build(int node, int par){
    depth.at(node) = depth.at(par)+1;

    up.at(node).at(0) = par;
    for(int i = 1; i<logN; i++){
        up.at(node).at(i) = up.at(up.at(node).at(i-1)).at(i-1);
    }

    for(auto itr : adjList.at(node)){
        if(itr != par){
            build(itr, node);
        }
    }
}

int getParent(int node){
    if(node == parent.at(node)) return node;

    return parent.at(node) = getParent(parent.at(node));
}

void merge(int a, int b){
    //merge b to a. a becomes the parent;

    a = getParent(a);
    b = getParent(b);

    if(a == b) return;

    parent.at(b) = a;
}

int getLCA(int a, int b){
    //get normal LCA first

    if(depth.at(a) != depth.at(b)){
        if(depth.at(a) < depth.at(b)) swap(a, b);

        int diff = depth.at(a) - depth.at(b);

        for(int i = 0; i<logN; i++){
            if(diff & (1<<i)) a = up.at(a).at(i);
        }
    }

    if(a == b) return a;

    for(int i = logN-1; i>-1; i--){
        if(up.at(a).at(i) != up.at(b).at(i)){
            a = up.at(a).at(i);
            b = up.at(b).at(i);
        }
    }

    return up.at(a).at(0);
}

int solve(int a, int b){
    a = getParent(a);
    b = getParent(b);
    int lca = getParent(getLCA(a, b)); //compressed LCA

    int ans = 0;

    while(a != lca){
        merge(getParent(up.at(a).at(0)), a);
        ans++;
        a = getParent(up.at(a).at(0));
    }

    while(b != lca){
        merge(getParent(up.at(b).at(0)), b);
        ans++;
        b = getParent(up.at(b).at(0));
    }

    return ans;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> m >> q;

    while((1<<logN) <= n) logN++;

    adjList = vector<vector<int>>(n);

    up = vector<vector<int>>(n, vector<int>(logN));
    depth = vector<int>(n, -1);

    parent = vector<int>(n);
    for(int i = 0; i<n; i++){
        parent.at(i) = i;
    }

    for(int i = 0; i<m; i++){
        int x, y;
        cin >> x >> y;
        x--, y--;

        adjList.at(x).push_back(y);
        adjList.at(y).push_back(x);
    }

    build(0, 0);

    while(q--){
        int x, y;
        cin >> x >> y;
        x--, y--;

        cout << solve(x, y) << "\n";
    }

    return 0;
}