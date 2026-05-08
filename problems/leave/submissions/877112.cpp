#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long q, x, y, type;
    deque<long long> line;
    unordered_multiset<long long> deleted;
    cin >> q;
    for(long long i = 0; i < q; i++){
        cin >> type;
        if(type == 1){
            cin >> x;
            line.push_back(x);
        }
        else if(type == 2){
            cin >> y;
            deleted.insert(y); 
        }
        else{
            while(deleted.count(line.front())){
                deleted.erase(deleted.find(line.front()));
                line.pop_front();
            }
            cout << line[0] << " ";
            line.pop_front();
        }
    }
}