#include<bits/stdc++.h>
using namespace std;
vector<int> ans;
void answer(){
    for (int i = 0;i<ans.size();i++){
        cout<<ans[i]<<" ";
    }
}

signed main(){
    int n,r,k;;
    cin>>n>>r>>k;
    priority_queue<pair<int,int> , vector<pair<int,int> > , greater<pair<int,int> > > pq;
    priority_queue<int,vector<int>, greater<int> > pq1;
    for (int i = 0;i<r;i++){
        int a,b;
        cin>>a>>b;
        pq.push(make_pair(b+(n-a),n-a));

    }
    int c = 0;
    int c1 = 0;
    ans.assign(n,-1);
    for (int i = 0;i<k;i++){
        if (!pq.empty()){
            int a = pq.top().first;
            int b = pq.top().second;

            pq.pop();
            c1 = max(c1,a);
            pq1.push(b);

        }
        else{
            answer();
            return 0;
        }
    }

    int t = k;
    for (int i = n-1;i>=0;i--){
        while (!pq1.empty() and pq1.top()<c){
            pq1.pop();
            t--;
        }
        while (t!=k){
            if (pq.empty()){answer();return 0;}
            int a= pq.top().first;
            int b=  pq.top().second;
            pq.pop();
            if (n-i-1>b) continue;
            c1 = a-(n-i-1);
            pq1.push(b);
            t++;
        }
        ans[i] = c1;
        c1--;
        c++;
    }
    answer();
    return 0;

}