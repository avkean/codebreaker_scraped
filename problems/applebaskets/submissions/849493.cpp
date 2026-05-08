#include <bits/stdc++.h>
using namespace std;
#define int long long
int k[1000000],m,n;
priority_queue<int,vector<int>,greater<int>> pq;

bool checker(int x){
    priority_queue<int,vector<int>,greater<int>> temp=pq;
    int cul=0;
    int cnt=n;
    while(!temp.empty() && temp.top() < x){
        cul += temp.top();
        temp.pop();
        cnt--;
    }
    return cul + cnt*x > m;
}

signed main(void){
    cin>>n>>m;
    for(int i=0;i<n;i++){
        cin>>k[i];
        pq.push(k[i]);
    }
    int ann=0;
    int low=0,high=m;
    while(low<=high){
        int mid=(low+high)/2;
        if(checker(mid)){
            high=mid-1;
        } else {
            low=mid+1;
            ann=mid;
        }
    }
    int taken=0;
    for(int i=0;i<n;i++){
        int take=min(k[i],ann);
        k[i]-=take;
        taken+=take;
    }
    int remaining=m-taken;
    for(int i=0;i<n && remaining>0;i++){
        if(k[i]>0){
            k[i]--;
            remaining--;
        }
    }
    for(int i=0;i<n;i++){
        cout<<k[i]<<' ';
    }
}
