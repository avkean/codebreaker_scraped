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
 // Hello this is Tyx2019's clone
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
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
// good luck
const int MS = 2005, mod = 1e9+9, INF = 3e18, blk = 400;
struct node {
	int S, E;
	int val = 0, lazy = 0;
	node *left = NULL, *right = NULL;
	node (int s, int e) {
		S = s;
		E = e;
		val = 0;
	}
	void create() {
		int M = (S+E)/2;
		if (S != E) {
			left = new node(S, M);
			right = new node(M+1, E);
		}
	}
	void propagate() {
		if (left == NULL or right == NULL) create();
		if (lazy == 0) return;
		val += lazy*(E-S+1);
		if (S != E) {
			left -> lazy += lazy;
			right -> lazy += lazy;
		}
		lazy = 0;
	}
	void update(int us, int ue, int v) {
		int M = (S+E)/2;
		propagate();
		if (S == us and E == ue) {
			lazy += v;
			return;
		}
		if (ue <= M) left -> update(us, ue, v);
		else if (us >= M+1) right -> update(us, ue, v);	
		else {
			left -> update(us, M, v);
			right -> update(M+1, ue, v);
		}
		left -> propagate();
		right -> propagate();
		val = left -> val + right -> val;
	}	
	int query(int qs, int qe) {
		int M = (S+E)/2;
		propagate();
		if (S == qs and E == qe) return val; 
		if (qe <= M) return left -> query(qs, qe);
		if (qs >= M+1) return right -> query(qs, qe);
		else return left -> query(qs, M) + right -> query(M+1, qe);
	}
} *root;
int n, m, pre1[MS], pre2[MS], end1[MS], end2[MS], inv[MS], root1, root2, cnt1 = 0, cnt2 = 0, ans[MS];
vector<int> adj1[MS], adj2[MS];
void init1(int x, int par) {
	pre1[x] = ++cnt1;
	for (auto v : adj1[x]) {
		if (v == par) continue;
		init1(v, x);
	}
	end1[x] = cnt1;
}
void init2(int x, int par) {
	pre2[x] = ++cnt2;
	for (auto v : adj2[x]) {
		if (v == par) continue;
		init2(v, x);
	}
	end2[x] = cnt2;
}
deque<pair<pii, pii>> que;
priority_queue<pair<pii, pii>, vector<pair<pii, pii>>, greater<pair<pii, pii>>> cur;
int32_t main() {
	hehe
	root = new node(0, MS);
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		int p, q; cin >> p >> q;
		if (p == 0) root1 = i;
		else {adj1[i].pb(p); adj1[p].pb(i);}
		if (q == 0) root2 = i;
		else {adj2[i].pb(q); adj2[q].pb(i);}
	}
	init1(root1, -1); init2(root2, -1);
	for (int i = 1; i <= n; i++) inv[pre1[i]] = i;
	for (int i = 1; i <= m; i++) {
		int a, b; cin >> a >> b;
		que.pb({{pre1[a], end1[a]}, {pre2[b], end2[b]}});
	}
	//for (auto it : que) cout << it.f.f << " " << it.f.s << " " << it.s.f << " " << it.s.s << '\n';
	//cout << '\n';
	sort(que.begin(), que.end());
	for (int i = 1; i <= n; i++) {
		while (!cur.empty() and cur.top().f.f < i) {
			root -> update(cur.top().s.f, cur.top().s.s, -1);
			cur.pop();
		}
		while (!que.empty() and que.front().f.f <= i) {
			cur.push({{que.front().f.s, que.front().f.f}, que.front().s}); 
			root -> update(que.front().s.f, que.front().s.s, 1);
			que.pop_front();
		}
		//for (auto it : cur) cout << it.f.f << " " << it.f.s << " " << it.s.f << " " << it.s.s << '\n';
		//cout << '\n';
		ans[inv[i]] = root -> query(pre2[inv[i]], pre2[inv[i]]);
	}
	for (int i = 1; i <= n; i++) cout << ans[i] << '\n';
}
