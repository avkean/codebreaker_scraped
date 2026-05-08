#include <bits/stdc++.h>
using namespace std;

#define int long long

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    //code!
    int q,k;
    cin >> q >> k;
    deque<pair<int,int>>times;
    int t;
    int v, total=0;
    int type;
    for (int i=0; i<q; i++){
        cin >> type;
        if (type == 1){
                cin >> t >> v;
                times.push_back({t,v});
                total += v;
            }
        else if(type == 2){
            cin >> t;
            // check and pop front:
            while((times.size() > 0)&&(times.front().first < t-k)){
                total -= times.front().second;
                times.pop_front();
                }
            cout << total << "\n";
            
            }
        
        }
    return 0;
    }

