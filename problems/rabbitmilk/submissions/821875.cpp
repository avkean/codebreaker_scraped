#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pi;
int n;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n;
    int ans=-1e18;

    vector<int> a(n), p(n);
    for(int i=0;i<n;i++){
        cin>>a[i]; p[i]=a[i];
        ans=max(ans,a[i]);

        if(!a[i]) continue;
        if(i && p[i-1]==0) continue;
        
        if(i) p[i]*=p[i-1];
    }


    // for(int i:a) cout<<i<<' ';
    // cout<<endl;
    // for(int i:p) cout<<i<<' ';
    // cout<<endl;

    // cout<<max(-3, -2)<<endl;

    int max_neg=1;

    for(int i=0;i<n;i++){
        ans=max(ans,p[i]);
        
        if(p[i]<0){
			ans=max(ans, p[i]/max_neg);
			if(max_neg==1) max_neg=p[i];
			else max_neg=max(max_neg,p[i]);
		}
            
		if(p[i]==0) max_neg=1;
        
        // cout<<a[i]<<endl;
        // cout<<i<<' '<<max_neg<<endl;
    }

    cout<<ans;
}