#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int N,Q;
	cin >> N >> Q;
	
	multiset<int> board;
	vector<int> control(N);
	int total = 0;
	
	for(int i=0;i<N;i++){
		cin >> control[i];
		board.insert(control[i]);
		total += control[i];
	}
	
	Q++;
	while(Q--){
		int min = *board.begin();
		
		cout << total-min << "\n";
		
		if(Q != 0){
			int iterator,newnum;
			cin >> iterator >> newnum;
			iterator--;
			int oldvalue = control[iterator];
			control[iterator] = newnum;
			
			total -= oldvalue;
			total += newnum;
			
			board.erase(board.find(oldvalue));
			board.insert(newnum);
		}
	}
	
	return 0;
}
