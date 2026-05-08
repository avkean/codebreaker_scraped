#include <bits/stdc++.h>
using namespace std;
#define int long long
// ASDFGHJFDSAFGWEHE



int solve(int B[], int n){
    int pf[n+1];
    pf[0] = 0;
    // input
    for (int i=0; i<n; i++){
        pf[i+1] = pf[i] + B[i];
        //cerr << pf[i+1]<<"\n";
        }
    //prefix sum

    int tp = 0; // turning point (point in array where sumr>suml)

    int suml = 0;
    int sumr = pf[n];

    for (int i=0; i<n; i++){
        
        if (sumr - B[i] < suml + B[i]){
            tp = i;
            //cerr <<" tp "<< i<<" "<<endl;
            break;
        }//if
        
        suml = suml + B[i];
        sumr = sumr - B[i];
    } //for

    //cerr << tp << " " << suml << " " << sumr << " ";


    int ans1 = 0;

    int sumv = B[tp];
    int v;

    for (v=tp+1; v<n; v++){
        if (sumv > suml)
            break;
        else
            sumv += B[v];
    }
    //cerr <<"\n v sumv: "<< v<< " "<< sumv<<" "<<suml<<endl;

    // ans1 = calc ans (suml, sumv)
    if (sumv > suml+1) ans1 = v-1;
    else ans1 = v;

    //cerr <<"\n ans1="<<ans1<<endl;
    
    return ans1;
}


int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    //code!
    
    int n;
    cin >> n;
    
    int B[n];
    
    for (int i=0; i<n; i++) cin >> B[i];
    
    int ans1 = solve(B, n);
    
    // reversing:
    int B2[n];
    for (int i = n-1; i>=0; i--)
        B2[i] = B[n-1-i];
    
    /*
    for (int i=0; i<n; i++) cout <<B2[i] <<" ";
    cout <<"\n";
    */
    
    
    int ans2 = solve(B2, n);
        
    if (ans1>ans2) cout << ans1;
    else cout << ans2;
    
    return 0;
    }

