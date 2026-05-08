/*
                                     :---:--:--::::::--:-:----:                                     
                               ::-:::.                         ::-:::                               
                       .*  -===..                                    :---                           
                     .-+*##=-------====-:                                :--:                       
                  :+##=.* -=            :=+-                                .-=:                    
               .+++-.  :-   -=.            .=+-                                .--.                 
             .++=-     +      -=              :*-                                 :-.               
            +*+-      :-        -=.             -*:                                 :=:             
           #*:        *           -=.             +-                                  .=            
        =:%+         -:             -=.            +-                                   --          
        -%:          *                -=.           *:                                    +.        
       :%-..        =.                  -=.          #                                     -:       
      :=#   ..      +                     -=.        ==                                     -=      
     ---+     .    =                        -=.      .#                                      .+     
    -: ==       .  =         :------::------:.-=.     %                                       .=    
   :-  ==        .=.     ---:.               :--#+.  .%                                        :-   
   =   .*        .+.. :=-                        :++ -+                                         =:  
  +     #.       +  -=:                            :*%-*:                                        *  
 :=     :#      :=:=   .                    :-----: =+-+                                         .+ 
 *       -*     *=-     . .-        :::::::.       :*  .#+.                                       + 
:-        -+   :#.        --::-----:              :*     ++=                                      .-
+          :*. *.    .:::::*%:                   ++       +.-=.                                    +
+           -#**----:       .=                 -*.         +  -=                                   =
*           +.#=+:           +  .           .=+:           =.   -=.                                =
=            -+  :++:         +   ..     .=+=              .=     -=.                              -
=            %-     :====-:.  =.  .:--===-                  *       -=.                            -
+           +--          .:--==#==-:.=                      +         -=.                          =
*           + *                =.    :                     .=           -=.                        =
+          =  *                 +                          =              -=.                      +
:-         =  .=                =:                         =                -=.                   .-
 *        +    =:                *                        *                   -=.                 + 
 :-      .+     =-               :-                     .+                      -=.              .+ 
  *      *       :=               *                    :=                         -=             *  
   =    :-         =:             .-                 .=:                            -=.         =:  
   -:   *           .=-            +               .=-                                -=       :-   
    =: -:              --:         :-           :--:                                    -=.   .=    
     =:+                  ----.     *       :---.                                         -= .+     
    --=*----------------------=*+=--=+--=+*+------------------------------------------------%+:.    
    :: :=                           +:-                                                    -- :.    
        .=.                                                                               =.        
          -=                                                                            -=          
           .=:                                                                        .=.           
             .=:                                                                    .+:             
               :--                                                                :-:               
                  --                                                            -=.                 
                    :--.                                                     --:                    
                       :--:                                              .--:                       
                          .-:-:                                      ::--.                          
                               :----.                          .:----                               
                                    .:::::::::-::::::--::::::::.                             
 */
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define debug(x) cerr << #x << " is " << x << "\n"
#define hehe ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define rep(i, a, b) for (int i = a; i <= b; i++)
#define repb(i, a, b) for (int i = b; i >= a; i--)
#define pii pair<int, int>
#define linebreak cout << "---------------------------------------------------------\n"
#define f first
#define s second
#define pb push_back
// good luck
const int MS = 1e5+5, mod = 1e9+7, INF = 3e18;
int n, g, a[MS], pref[MS], dp[MS][25], fw[MS], ans = 0, l, r;
int query(int p) {
	int sum = 0;
	for (; p; p -= (p&-p)) sum += fw[p];
	return sum;
}
void update(int p, int v) {
	for (; p <= n; p += (p&-p)) fw[p] += v;
}
inline void backadd(int x) {
	// count number of elements greater than 
	ans += query(n)-query(a[x]);
	update(a[x], 1);
}
inline void frontadd(int x) {
	ans += query(a[x]-1);
	update(a[x], 1);
}
inline void backsub(int x) {
	ans -= (query(n)-query(a[x]));
	update(a[x], -1);
}
inline void frontsub(int x) {
	ans -= query(a[x]-1);
	update(a[x], -1);
}
int c(int L, int R) {
	while (r < R) backadd(++r);
	while (l > L) frontadd(--l);
    while (l < L) frontsub(l++);
    while (r > R) backsub(r--);
    return ans;
}
void dnc(int l, int r, int optl, int optr, int k) {
	if (l > r) return;
	int m = (l+r)>>1;
	int best = INF, opt = -1;
	for (int j = optl; j <= min(m-1, optr); j++) {
		int cur = dp[j][k-1]+c(j+1, m);
		if (cur < best) best = cur, opt = j;  
	}
	dp[m][k] = best;
	dnc(l, m-1, optl, opt, k);
	dnc(m+1, r, opt, optr, k);
}
int32_t main() {
	memset(fw, 0, sizeof(fw));
	cin >> n >> g;
	for (int i = 1; i <= n; i++) cin >> a[i];
	l = n+1, r = n;
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= g; j++) dp[i][j] = INF/2;
	}
	dp[0][0] = 0;
	for (int i = 1; i <= g; i++) {
		dnc(1, n, 0, n, i);
	}
	cout << dp[n][g];
}
