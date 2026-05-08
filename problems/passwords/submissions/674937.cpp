#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
using namespace __gnu_pbds;
typedef long long ll;
typedef unsigned long long ull;
template <typename T> using oset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
#define endl "\n"
#define DBG(x) cerr << #x << " = " << x << endl;
#define LINE cerr << "====================" << endl;
#define forn(n) for(int i = 0; i < n; i++)
#define forin(a, n) for(int i = a; i < n; i++)
#define mostrar(v) if(true) { for(auto &it : v) cout << it << " "; cout << endl; }
#define pb push_back
#define all(v) v.begin(), v.end()
#define fastio ios::sync_with_stdio(false); cin.tie(0);
const ll INF = 1e18;
vector<vector<int>> grafo;
vector<bool> visited;
void DFS(int nodo){
    visited[nodo] = true;
    for(auto &it:grafo[nodo]) if(!visited[it]) DFS(it);
}

int main() {
    fastio;
    int n; cin >> n;
    vector<string> v(n);
    grafo.resize(27);
    visited.resize(27);
    set<char> cj;
    for(auto &it:v) cin >> it;
    // lo vamos a pasar a numeros 
    for(int i=0; i<n; i++){
        vector<int> nodos;
        for(int j=0; j<v[i].size(); j++){
            cj.insert(v[i][j]);
            int nro = v[i][j] - 96;
            nodos.pb(nro);
        }
        for(int i=1; i<nodos.size(); i++){
            //cout << nodos[i] << " ";
            grafo[nodos[i]].pb(nodos[i-1]);
            grafo[nodos[i-1]].pb(nodos[i]);
        }
        //cout << endl;
    }
    
    int ans = 0;
    for(auto &it:cj){
        int nodo = it - 96;
        if(!visited[nodo]){
            DFS(nodo);
            ans++;
        }
    }
   // cout << endl;
    cout << ans << endl;
    return 0;
}