#include <bits/stdc++.h>
using namespace std;

signed main(){
	int n,q,m; cin >> n >> q >> m;
	vector<int> robots(n);
	vector<int> cmd(q);

	for(int i=0; i<n; i++){
		cin >> robots[i];
	}
	for(int i=0; i<q; i++){
		cin >> cmd[i];
	}
	
	set<int> position(robots.begin(), robots.end());
	
	for(int i=0; i<q; i++){
		set<int> new_position;
		
		for (set<int>::iterator it = position.begin(); it != position.end(); ++it) {
    		int pos = *it;
    		int clockwise = (pos + cmd[i]) % m;
    		int anticlockwise = (pos - cmd[i] + m) % m;
    		new_position.insert(clockwise);
    		new_position.insert(anticlockwise);
		}
		
		position = new_position;
	}
	
	cout << position.size() << endl;
	
}