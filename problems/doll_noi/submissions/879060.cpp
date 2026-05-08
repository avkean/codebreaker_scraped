#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    int n; cin >> n;
    
    // For each run: store start->len and end->start
    map<int,int> startToLen; // run start -> run length
    map<int,int> endToStart; // run end   -> run start
    set<int> present;
    
    long long ans = 0;
    auto ceil2 = [](long long k){ return (k+1)/2; };
    
    for(int i = 0; i < n; i++){
        int x; cin >> x;
        
        if(!present.count(x)){
            present.insert(x);
            
            bool hasLeft  = present.count(x-1);
            bool hasRight = present.count(x+1);
            
            if(!hasLeft && !hasRight){
                startToLen[x] = 1;
                endToStart[x] = x;
                ans += 1;
            }
            else if(hasLeft && !hasRight){
                // left run ends at x-1
                int ls = endToStart[x-1];
                int ll = startToLen[ls];
                ans -= ceil2(ll);
                // extend: new end is x
                endToStart.erase(x-1);
                startToLen[ls] = ll+1;
                endToStart[x] = ls;
                ans += ceil2(ll+1);
            }
            else if(!hasLeft && hasRight){
                // right run starts at x+1
                int rl = startToLen[x+1];
                ans -= ceil2(rl);
                // new run starts at x, ends at same place
                int re = x+1 + rl - 1; // old end of right run
                startToLen.erase(x+1);
                startToLen[x] = rl+1;
                endToStart[re] = x;
                ans += ceil2(rl+1);
            }
            else {
                // merge left run, x, right run
                int ls = endToStart[x-1];
                int ll = startToLen[ls];
                int rl = startToLen[x+1];
                int re = x+1 + rl - 1;
                ans -= ceil2(ll);
                ans -= ceil2(rl);
                int newLen = ll + 1 + rl;
                startToLen.erase(ls);  // will re-add
                startToLen.erase(x+1);
                endToStart.erase(x-1);
                endToStart.erase(re);
                startToLen[ls] = newLen;
                endToStart[re] = ls;
                ans += ceil2(newLen);
            }
        }
        // duplicate: ans unchanged
        
        cout << ans;
        if(i < n-1) cout << ' ';
    }
    cout << '\n';
}