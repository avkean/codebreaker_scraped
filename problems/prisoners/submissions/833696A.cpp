#include "swapper.h"
#include <set>
#include <vector>
using namespace std;

void swapper(int N, int boxes[]) {
	vector<int> cycle;
	set<int> safe;
	
	for(int i=0;i<2*N;i++){
		auto it = safe.find(i);
		if (it != safe.end()) continue;
		
		int cur = i;
		
		while (safe.find(cur) == safe.end()){
			cycle.push_back(cur);
			safe.insert(cur);
			cur = boxes[cur];
		}
		
		if ((int)cycle.size() > N){
			swapKeys(cycle[N],i);
		}
		cycle.clear();
	}
}
