#include <bits/stdc++.h>
using namespace std;
int level = 0;

bool compare(pair<int,int> a, pair<int,int> b){
    return a.first < b.first; 
}

int main(){
    cin.tie(0); // Fast IO, DO NOT FORGET!!
    cout.sync_with_stdio(false);
	int count;
	cin >> count;
	deque<pair<int,int>> monsters;
	for(int i = 0; i < count; i++){
	    int first, second;
	    cin >> first;
	    cin >> second;
	    //cout << "z";
	    monsters.push_front(make_pair(first, second));
	    //cout << count;
	}
	//cout << "test";
	sort(monsters.begin(), monsters.end());
	priority_queue<int, vector<int>, greater<int>> minHeap;
	while(true){
	    
	    if(monsters.size()!=0){
	        
	        
	        
            while(monsters[0].first <= level){
                //cout << monsters[0].first;
                minHeap.push(monsters[0].second);
                monsters.pop_front();
                if(monsters.size() == 0){
                    break;
                }
                //cout << monsters[0].first;
                //cout << (monsters[0].first <= level);
            }  
	    }    
            //cout << "/";
            
            //cout << minHeap.size() << "." << minHeap.top() << "/";
            bool metabreak = false;
            if(minHeap.size()==0){break;}
            while(true){
                if(minHeap.size() == 0){
                    break;
                    metabreak = true;
                    level--;
                }
            
                if(minHeap.top() < level){
                    minHeap.pop();
                    //cout << "n";
                } else {
                    minHeap.pop();
                    level++;
                    break;}
            }
            if(metabreak){break;}
            
            
            //if(monsters.size()== 0){break;}
            
	}
	cout << level;
}



