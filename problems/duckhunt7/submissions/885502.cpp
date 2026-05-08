#include <bits/stdc++.h>
using namespace std;

int main() {
	int N,temp1,temp2;
    cin>>N;
    vector<int> arr[N];
    //contains positions of ducks w same huntability
    for(int i = 0; i<N; i++){
        cin>>temp1;
        cin>>temp2;
        arr[temp2-1].push_back(temp1);
    }
    long long l[N],r[N];
    int a = 0;
    while(arr[a].size() == 0){
        a+=1;
    }
    sort(arr[a].begin(),arr[a].end());
    l[a] = 0;
    r[a] = 0;
    l[a] += abs(arr[a].back());
    l[a] += arr[a].back() - arr[a].front();
    r[a] += abs(arr[a].front());
    r[a] += arr[a].back()-arr[a].front();
    //cout<<a<<" "<<l[a]<<" "<<r[a]<<"\n";
    int coord_l = arr[a].front(), coord_r = arr[a].back();
    for(int i = a+1; i<N; i++){
        if(arr[i].size() == 0){
            l[i] = l[i-1];
            r[i] = r[i-1];
        }
        else{
            sort(arr[i].begin(),arr[i].end());
            //cout<<i<<" ";
            l[i] = min(l[i-1]+abs(arr[i].back()-coord_l),r[i-1]+abs(arr[i].back()-coord_r));
            //cout<<l[i]<<" ";
            l[i] += arr[i].back()-arr[i].front();
            r[i] = min(l[i-1]+abs(arr[i].front()-coord_l),r[i-1]+abs(arr[i].front()-coord_r));
            r[i] += arr[i].back()-arr[i].front();
            coord_l = arr[i].front();
            coord_r = arr[i].back();
        }
        //cout<<l[i]<<"\n";
    }
    cout<<min(l[N-1]+abs(coord_l),r[N-1]+abs(coord_r));
}
