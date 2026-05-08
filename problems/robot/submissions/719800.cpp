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
#define forn(n) for(ll i = 0; i < n; i++)
#define forin(a, n) for(ll i = a; i < n; i++)
#define mostrar(v) if(true) { for(auto &it : v) cout << it << " "; cout << endl; }
#define pb push_back
#define all(v) v.begin(), v.end()
#define fastio ios::sync_with_stdio(false); cin.tie(0);
const ll INF = 1e18;
vector<ll> nxtR, nxtL;
vector<ll> ansR, ansL;
ll N;
ll moverL(ll pos);
ll moverR(ll pos){
    if(ansR[pos] != -1) return ansR[pos];
    ll x = nxtR[pos];
    if(x == -1) return (N-pos);
    return ansR[pos] = (x-pos) + moverL(x);
}
ll moverL(ll pos){
    if(ansL[pos] != -1) return ansL[pos];
    ll x = nxtL[pos];
    if(x == -1) return pos+1;
    return ansL[pos] = (pos-x) + moverR(x); 
}

int main() {
    fastio;
    ll n; cin >> n;
    N = n;
    vector<ll> v(n);
    for(auto &it:v) cin >> it;
    // okey okey okey, esperate tantito q con DP td es mas facil, primero vamos a poner el stack
    stack<ll> pila;
    //vector<ll> nxtR(n), nxrL(n);
    nxtR.resize(n, -1);
    nxtL.resize(n, -1);
    ansR.resize(n, -1);
    ansL.resize(n, -1);
    for(ll i=0; i<n; i++){
        while(!pila.empty() && v[i] > v[pila.top()]){
            nxtR[pila.top()] = i;
            pila.pop();
        }
        pila.push(i);
    }
    // vaciamos la pila
    while(!pila.empty()) pila.pop();
    for(ll i=n-1; i>=0; i--){
        while(!pila.empty() && v[i] > v[pila.top()]){
            nxtL[pila.top()] = i;
            pila.pop();
        }
        pila.push(i);
    }
    // vemos lo de next
    //cout << "nextR: "; mostrar(nxtR);
   // cout << "nextL: "; mostrar(nxtL);
    // ahora como hacemos xd ???
   // cout << "tamo aca" << endl;
    for(ll i=0; i<n; i++){
        cout << moverR(i) << " ";
    }
    cout << endl;
    return 0;
}