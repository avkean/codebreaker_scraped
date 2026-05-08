#include<bits/stdc++.h>
using namespace std;


const int mxN=1e6;
int n;
long long arr[mxN],ans=LLONG_MIN;


void solve() {
   cin >> n;
   long long last=1,bgN=1,smP=LLONG_MAX,curr;
   for(int i=0;i<n;++i){
        cin >> arr[i];
        if(arr[i]==0){
            ans = max(ans,0LL);
            last=1;
            bgN=1;
            smP=LLONG_MAX;
            continue;
        }
        curr = last*arr[i];

        if(last>0){
            smP = min(smP,last);

        }
        else if(bgN == 1 || last > bgN){
            bgN = last;

        }

        if(curr>0) ans = max(ans,curr/smP);
        else ans = max(ans, curr/bgN);
        last = curr;



   }

   cout << ans;



}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}
