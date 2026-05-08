#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<ll,ll>


signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n,t;
    cin>>n>>t;
    
    int c[n];
    for (int i=0; i<n; i++) {
    	cin>>c[i];
    }
    
    int total=0;
    if (t==0) {
    	//scramble
    	for (int i=0; i<n; i++) {
    		if (c[i] == i+1) {
    			if (c[i+1] == i+2) {
    				i++;
    			}
    			total++;
    		}
	    }
	    total *=2;
    	
    } else {
    	//sorted
    	for (int i=0; i<n; i++) {
    		total += abs(c[i]-(i+1));
	    }
    }
    cout<<total;
    return 0;
}