#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, q;
    cin >> n >> q;
    
    int count = 0;
    queue<int> disk;
    
    for (int i = 0; i < q; i++) {
		string x; cin >> x;
		
		if (x == "Push") {
			int y; cin >> y;
			if (count == n) {
				disk.pop();
				disk.push(y);
			}
			else {
				disk.push(y); 
				count++;
			}
		}
		else if (x == "Play") {
			if (disk.empty()) cout << -1 << endl;
			else cout << disk.front() << endl;
		}
		else if (x == "Pop") {
			if (!disk.empty()) {
				disk.pop();
				count--;
			}
		}
    }
    return 0;
}
