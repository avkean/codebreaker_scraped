#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	//points a(ax, ay), b(bx, by)
	//-1 <= (by-ay)/(bx-ax) <= 1
	int n; cin>>n;
	vector<pair<double,double>> a(n);
	for(int i = 0; i < n; i++){
	    cin>>a[i].first>>a[i].second;
	}
	int ans = 0;
	for(int i = 0; i < n; i++){
	    for(int j = i+1; j < n; j++){
	        //if(a[j].first == a[i].first)
	            //continue;
	        double m = (a[j].second-a[i].second)/(a[j].first-a[i].first); 
	        if(m >= -1 && m <= 1){
	            ans++;
	        }
	    }
	}
	cout << ans;
}
