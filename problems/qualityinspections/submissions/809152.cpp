#include <bits/stdc++.h>
using namespace std;
#define int long long 
typedef pair<int,int> pi;
int q;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>q;

    vector<pi> ops;
    deque<int> dq;
    multiset<int> ms;

    int t,x;
    while(q--){
        cin>>t;
        if(t==1){
            cin>>x;
            ops.push_back({1,x});

            dq.push_back(x);
            ms.insert(x);
        }else if(t==2){
            ops.push_back({2,dq.front()});

            auto it=ms.lower_bound(dq.front());
            ms.erase(it);
            dq.pop_front();
        }else if(t==3){    
            pi last=ops.back(); ops.pop_back();

            // cout<<last.first<<' '<<last.second<<endl;
            
            if(last.first==1){
                auto it=ms.lower_bound(dq.back());
                ms.erase(it);
                dq.pop_back();
            }else{
                dq.push_front(last.second);
                ms.insert(last.second);
            }
        }else{
            auto it=ms.begin();
            cout<<*it<<"\n";
        }
    }
}