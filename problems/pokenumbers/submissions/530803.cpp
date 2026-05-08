#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds; 

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

ll conv(string s){
    bitset<64> bits(s);
    ll number = bits.to_ulong();
    return number;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll x, y; cin >> x >> y;
    bitset<9> bx(x); bitset<9> by(y);
    string sx = bx.to_string(), sy = by.to_string();
    
    //cout << sx << " " << sy << "\n";
    
    string poke;
    for (int i=0; i<(int)sx.length(); i++) poke += sx[i], poke += sy[i];
    
    //cout << poke << "\n";
    
    cout << conv(poke);

    return 0;
}