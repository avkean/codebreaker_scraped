#include <bits/stdc++.h>
using namespace std;

int main() {
	
	int N, M;
	cin >> N >> M;

	vector<int> v;
	
	vector<int> S;
	
	int llis = 0;  // longest lis so far
	int minl = 0;  // min length subarray for this lis length

	for(int i=0; i<N; i++){
	    
	    int x;
	    cin >> x;
	    
	    auto it = lower_bound(v.begin(), v.end(), x);
        
        if(it==v.end()){
            v.push_back(x);
            
            if(S.empty()){
                S.push_back(0);
            }else{
                S.push_back(S.back());
            }
            
        }else{
            *it = x;
            
            int index = it - v.begin();
            
            if(index == 0){
                S[0] = i;
            }else{
                S[index] = S[index-1];
            }
        }
        
        
        if(v.size() > llis){
            llis = v.size();
            minl = i - S.back() + 1;
        }
        
        
        if(v.size() == llis){
            minl = min(minl, i-S.back() + 1);
        }
	    
	}
	
	cout << minl;

}
