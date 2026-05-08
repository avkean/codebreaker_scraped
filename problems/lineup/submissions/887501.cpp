#include <bits/stdc++.h>
using namespace std;

bool allcowsfound(unordered_map<long long, long long> &map, set<long long> &uniqid){
    for (auto id : uniqid){
        if (map[id] == 0){
            return false;
        }
    }
    return true; 
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //use sliding window, loop thru all L
    //for all L, find smallest possible window with all elements. use multiset, keep track of which id of cows are inside using multiset
    long long n;
    cin >> n;
    unordered_map<long long, long long> map;
    set<long long> uniqid;
    vector<pair<long long, long long>> cows(n);
    
    for (long long i = 0; i < n; i++){
        cin >> cows[i].first >> cows[i].second;
        uniqid.insert(cows[i].second);
    }
    sort(cows.begin(), cows.end());
    for (auto id : uniqid){
        map[id] = 0;
    }
    long long r = 0;
    long long idremoved;
    bool terminate;
    long long minlen = cows[n - 1].first - cows[0].first;
    for (long long l = 0; l < n; l++){
        if (l == 0){
            while (not allcowsfound(map, uniqid) and r < n){
                map[cows[r].second]++;
                r++;
            }
            if (r < n){
                minlen = min(minlen, cows[r-1].first - cows[l].first);
                //cout << "minlen" << minlen << '\n';
            }
        } else {
            //cout << idremoved << '\n';
            if (map[idremoved] == 0){
                terminate = true;
                while (r < n){
                    if (idremoved == cows[r].second){
                        r++;
                        map[idremoved]++;
                        minlen = min(minlen, cows[r-1].first - cows[l].first);
                        //cout << "minlen" << minlen << '\n';
                        terminate = false;
                        break;
                    }
                    map[cows[r].second]++;
                    r++;
                }
                if (terminate){
                    cout << minlen;
                    return 0;
                }
            } else {
                minlen = min(minlen, cows[r-1].first - cows[l].first);
                //cout << "minlen" << minlen << '\n';
            }
        }
        idremoved = cows[l].second;
        map[idremoved]--;
    }
    cout << minlen;
    return 0;
}

//everytime a cow is removed when window slides right, note down the cow's id if map[id] = 0 after removal