#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pll pair <ll,ll>
#define f first
#define s second
#define rep(i,a,b) for (ll i = (a); i<(b); i++) // rep stands for repeat
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)

const ll maxn = 2e5+23; // wow cool initialising array thing
ll freq[maxn]; // frequency array


bool cmp(pll a, pll b){ // comparator code
	return a.f + a.s < b.f + b.s;	
}


template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

const bool dbg = false;
const bool tc = false;

ll ans = -1;
void solve() {
	
	ll n, q, k; cin >> n >> q >> k;
	vector <ll> health(n+5);
	for (int i=1; i<=n; i++){
		cin >> health[i];
	}
	
	vector <ll> pmax(n+5);
	vector <ll> smax(n+5);
	
	pmax [k] = health[k];
	smax[k] = health[k];
	
	for (int i = k-1; i>0; i--){
		pmax[i] = max(pmax[i+1], health[i]);
	}
	
	for (int i = k+1; i<=n; i++){
		smax[i] = max(smax[i-1], health[i]);
	}
	
	
	for (int i=0; i<q; i++){
		ll l, r; cin >> l >> r;
		
		ans = max(pmax[l], smax[r]);	

		cout << ans << "\n";
	}

	return;
}

int main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	 ll t;
    if (tc) cin >> t;
    else t=1;

    while (t--) solve();

    return 0;
}





/*

░██████╗████████╗░█████╗░██████╗░  ██████╗░██╗░░░██╗░█████╗░██╗░░██╗  ██╗░░██╗██╗░░░██╗███╗░░██╗████████╗░██████╗
██╔════╝╚══██╔══╝██╔══██╗██╔══██╗  ██╔══██╗██║░░░██║██╔══██╗██║░██╔╝  ██║░░██║██║░░░██║████╗░██║╚══██╔══╝██╔════╝
╚█████╗░░░░██║░░░██║░░██║██████╔╝  ██║░░██║██║░░░██║██║░░╚═╝█████═╝░  ███████║██║░░░██║██╔██╗██║░░░██║░░░╚█████╗░
░╚═══██╗░░░██║░░░██║░░██║██╔═══╝░  ██║░░██║██║░░░██║██║░░██╗██╔═██╗░  ██╔══██║██║░░░██║██║╚████║░░░██║░░░░╚═══██╗
██████╔╝░░░██║░░░╚█████╔╝██║░░░░░  ██████╔╝╚██████╔╝╚█████╔╝██║░╚██╗  ██║░░██║╚██████╔╝██║░╚███║░░░██║░░░██████╔╝
╚═════╝░░░░╚═╝░░░░╚════╝░╚═╝░░░░░  ╚═════╝░░╚═════╝░░╚════╝░╚═╝░░╚═╝  ╚═╝░░╚═╝░╚═════╝░╚═╝░░╚══╝░░░╚═╝░░░╚═════╝░

        ,----,
   ___.`      `,
   `===  .     :
     `'.      .'
        )    (                   ,
       /      \_________________/|
      /                          |
     |                           ;
     |               _____       /
     |      \       ______7    ,'
     |       \    ______7     /
      \       `-,____7      ,'   
^~^~^~^`\                  /~^~^~^~^
  ~^~^~^ `----------------' ~^~^~^
 ~^~^~^~^~^^~^~^~^~^~^~^~^~^~^~^~
 
 */
