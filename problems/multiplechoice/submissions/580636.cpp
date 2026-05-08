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
const int MS = 1e5+5, mod = 1e9+9, INF = 3e18, blk = 400;
int n;
struct pt{
    int x, y;
    bool operator == (pt const& t) const {
        return x == t.x && y == t.y;
    }
};
vector<pt> pts[MS];

int orientation(pt a, pt b, pt c) {
    int v = a.x*(b.y-c.y)+b.x*(c.y-a.y)+c.x*(a.y-b.y);
    if (v < 0) return -1; // clockwise
    if (v > 0) return +1; // counter-clockwise
    return 0;
}
bool cw(pt a, pt b, pt c, bool include_collinear) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}
bool collinear(pt a, pt b, pt c) { return orientation(a, b, c) == 0; }

void convex_hull(int ind, bool include_collinear = true) {
    pt p0 = *min_element(pts[ind].begin(), pts[ind].end(), [](pt a, pt b) {
        return make_pair(a.y, a.x) < make_pair(b.y, b.x);
    });
    sort(pts[ind].begin(), pts[ind].end(), [&p0](const pt& a, const pt& b) {
        int o = orientation(p0, a, b);
        if (o == 0)
            return (p0.x-a.x)*(p0.x-a.x) + (p0.y-a.y)*(p0.y-a.y)
                < (p0.x-b.x)*(p0.x-b.x) + (p0.y-b.y)*(p0.y-b.y);
        return o < 0;
    });
    if (include_collinear) {
        int i = (int)pts[ind].size()-1;
        while (i >= 0 && collinear(p0, pts[ind][i], pts[ind].back())) i--;
        reverse(pts[ind].begin()+i+1, pts[ind].end());
    }

    vector<pt> st;
    for (int i = 0; i < (int)pts[ind].size(); i++) {
        while (st.size() > 1 && !cw(st[st.size()-2], st.back(), pts[ind][i], include_collinear))
            st.pop_back();
        st.push_back(pts[ind][i]);
    }

    if (include_collinear == false && st.size() == 2 && st[0] == st[1])
        st.pop_back();

    pts[ind] = st;
}
void reorder(vector<pt> & P){
    int pos = 0;
    pii ming = {INF, INF};
    for(int i = 0; i < P.size(); i++){
       ming = min(ming, {P[i].x, P[i].y});
    }
    for (int i = P.size()-1; i >= 0; i--) {
		if (make_pair(P[i].x, P[i].y) == ming) pos = i;
	}
    rotate(P.begin(), P.begin() + pos, P.end());
}
pii loc = {0, 0};
vector<pii> disp;
int fuck(pii a) {
	return !(a.f > 0 or (a.f == 0 and a.s > 0));
}
int32_t main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int g; cin >> g;
		for (int j = 1; j <= g; j++) {
			int x, y; cin >> x >> y;
			pt temp; temp.x = x; temp.y = y;
			pts[i].pb(temp);
		}
		convex_hull(i); reverse(pts[i].begin(), pts[i].end());
		reorder(pts[i]);
		loc = {loc.f + pts[i][0].x, loc.s + pts[i][0].y};
		// oriented in clockwise manner
		for (int j = 1; j <= pts[i].size(); j++) {
			disp.pb({pts[i][j%pts[i].size()].x-pts[i][j-1].x, pts[i][j%pts[i].size()].y-pts[i][j-1].y});
		}
	}
	sort(disp.begin(), disp.end(), [](pii a, pii b) {
		if (fuck(a) != fuck(b)) return fuck(a) < fuck(b);
		return a.f*b.s > a.s*b.f;
	});
	int ans = 0;
	for (auto it : disp) {
		ans = max(ans, loc.f*loc.f+loc.s*loc.s);
		loc = {loc.f + it.f, loc.s + it.s};
	}	
	cout << ans;
}

