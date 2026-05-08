#include <bits/stdc++.h>
#define int long long
#define INF 1e18
#define MOD 1000000007
#define debug(x) if(1) cout << #x << " is " << x << endl;
using namespace std;
const int maxN = 1e5 + 5;

main(){
	int T;
	cin >> T;
	for(int i=1;i<=T;i++){
		cout << "Case #" << i << ": ";
		long double C, F, X;
		long double rate = 2;
		cin >> C >> F >> X;
		long double ans = INF;
		long double time = 0;
		for(int j=0;j<100000;j++){
			ans = min(ans, time + X / rate);
			time += C / rate;
			rate += F;
		}
		cout << fixed;
		cout << setprecision(7);
		cout << ans << '\n';
	}
}
			
