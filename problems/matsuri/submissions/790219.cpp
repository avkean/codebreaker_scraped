#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define loop(i,a,n) for (long long i = (a); i < (n); i++)
#define rloop(i,n,a) for (long long i = (n); i >= (a); i--)
inline long long readint() {
  long long x = 0;
  char ch = getchar_unlocked();
  while (ch < '0' || ch > '9')
    ch = getchar_unlocked();
  while (ch >= '0' && ch <= '9') {
    x = x * 10 + ch - '0';
    ch = getchar_unlocked();
  }
  return x;
}
//when you would normally do
//cin >> variable;

//do
//variable = readint();
//instead

inline void print(long long x, bool space=true){
	if(x > 9)print(x / 10, false);
	putchar_unlocked(x % 10 + '0');
	if (space) putchar_unlocked(' ');
}
//when you would normally do
//cout << variable << ' ';
//do
//print(variable);
//instead

//spaces are AUTOMATICALLY added after printing integers
//DO NOT add your own

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, q, k; 
    n = readint(); q = readint(); k = readint();
    vector<ll> v(n);
    vector<ll> startleft(n);
    vector<ll> startright(n);
    loop(i, 0, n){
        v[i] = readint();
        startleft[i] = v[i] - i*k;
        startright[i] = v[i] - (n-1-i)*k;
    }
    vector<ll> pfmax(n);
    vector<ll> sfmax(n);
    ll max1 = LLONG_MIN;
    ll max2 = LLONG_MIN;
    rloop(i, n-1, 0){
        max1 = max(max1, startleft[i]);
        sfmax[i] = max1;
    }
    loop(i, 0, n){
        max2 = max(max2, startright[i]);
        pfmax[i] = max2;
    }
    vector<ll> ans(n);
    loop(i, 0, n){
        ans[i] = sfmax[i] + i*k;
    }
    rloop(i, n-1, 0){
        ans[i] = max(ans[i], pfmax[i] + (n-1-i)*k);
    }
    while(q--){
        ll idx;
        idx = readint();
        ll answer = max(ans[idx], 0LL);
        print(answer);
    }
}
