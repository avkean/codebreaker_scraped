#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	long long N,E,A,B,D,pos,current,x;
	vector<long long> distances;
	vector<vector<vector<int>>> roads;
	cin >> N >> E;
	for(int i=0;i<N;i++){
		roads.push_back({});
	}
	for(int i=0;i<E;i++){
		cin >> A >> B >> D;
		roads[A-1].push_back({B-1,D});
		roads[B-1].push_back({A-1,D});
	}
	for(int i=0;i<2097152;i++){
		distances.push_back(10000000000);
	}
	distances[1048576]=0;
	pos=1048576/2;
	while(pos>0){
		distances[pos]=min(distances[2*pos],distances[2*pos+1]);
		pos/=2;
	}
	while(true){
		current=1;
		while(current<1048576){
			if(distances[current]==distances[2*current]){
				current*=2;
			}
			else{
				current=2*current+1;
			}
		}
		if(current==N+1048575){
			cout << distances[current];
			break;
		}
		for(int i=0;i<roads[current-1048576].size();i++){
			if(distances[roads[current-1048576][i][0]+1048576]<20000000000){
				x=distances[current];
				if(x<roads[current-1048576][i][1]){
					x=roads[current-1048576][i][1];
				}
				if(distances[roads[current-1048576][i][0]+1048576]>x){
					distances[roads[current-1048576][i][0]+1048576]=x;
					pos=(roads[current-1048576][i][0]+1048576)/2;
					while(pos>0){
						distances[pos]=min(distances[2*pos],distances[2*pos+1]);
						pos/=2;
					}
				}
			}
		}
		distances[current]=20000000000;
		pos=current/2;
		while(pos>0){
			distances[pos]=min(distances[2*pos],distances[2*pos+1]);
			pos/=2;
		}
	}
}