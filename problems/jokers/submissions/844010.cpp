#include <iostream>
#include <algorithm>
#include <fstream>
#include <queue>
using namespace std;
#define int long long

int n, m, x = 0;
vector<int> chip, mult;

bool f(int k, int x){
    int y = 0, ycurr;
    for(int i=0;i<=min(k,n);++i){
        ycurr=1;
        if (i>0) ycurr *= chip[i-1];
        int j = min(k - i, m);
        if(j>0) ycurr *= mult[j-1];
        y = max(y, ycurr);
    }
    
    return y >= x;
}

void solve(){
	int ans = 0;
	int tc; cin >> tc;
	for (int t = 1; t <= tc; t++){
		cin >> n >> m >> x;
		chip.resize(n, 0); mult.resize(m, 0);
		for (int i = 0; i < n; i++) cin >> chip[i];
		for (int i = 0; i < m; i++) cin >> mult[i];
		
		sort(chip.begin(), chip.end(), greater<int>());
		sort(mult.begin(), mult.end(), greater<int>());
		
		chip[0] += 1; mult[0] += 1;
		for (int i = 1; i < n; i++) chip[i] = chip[i-1] + chip[i];
		for (int i = 1; i < m; i++) mult[i] = mult[i-1] + mult[i];
		
		/*for (int i = 0; i < n; i++) cout << chip[i] << ' ';
		cout << endl;
		for (int i = 0; i < m; i++) cout << mult[i] << ' ';
		cout << endl;*/
		
		int l = 0, r = m+n;
		while (l < r){
			int mid = (l+r)/2;
			// cout << mid << ' ';
			if (f(mid, x)) r = mid;
			else l = mid+1;
		}
		cout << endl;
		// if (f(l, x)) cout << l << ' ' << t; else cout << -1 << ' ' << t;
		// cout << endl;
		ans = (f(l, x)) ? ans + l*t : ans + (-1*t);
	}
	
	cout << ans << endl;
		
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
