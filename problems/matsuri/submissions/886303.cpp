#include <bits/stdc++.h>
using namespace std;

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
#define int long long
long long a[5000006];
long long prefmax[5000006];
long long sufmax[5000006];
signed main(){
	//your code here...
    int n,q,k;
    n = readint();
    q = readint();
    k = readint();
    
    for(int i = 1; i <= n; i++) a[i] = readint();
    prefmax[0] = -1e18;
    for(int i = 1; i <= n; i++) 
    {
        prefmax[i] = max(prefmax[i-1],a[i] - (n+1-i)*k);
    }
    sufmax[n+1] = -1e18;
    for(int i = n; i >= 1; i--) sufmax[i] = max(sufmax[i+1], a[i]-i*k);
    
    while(q--)
    {
        int x;
        x = readint() + 1;
        print(max(prefmax[x] + (n-x+1)*k, sufmax[x] + x*k));
    }
}
