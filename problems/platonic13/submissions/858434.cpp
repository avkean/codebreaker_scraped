#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, d, size, anchor, temp, sum=0;
    cin >> n >> d;

    vector <int> Vec(n);
    for (int i=0; i<n; i++){
        cin >> Vec[i];
    }

    auto it = unique(Vec.begin(), Vec.end());
    Vec.erase(it, Vec.end());

    sort(Vec.begin(), Vec.end());

    if (n==1){
        cout << 2*d + 1; return 0;
    }
    
    size = Vec.size();
    for (int i=0; i<size; i++){
        if (i==0){
            sum += d;
            if (Vec[0]+d<Vec[1]){
                sum += d;
                anchor = Vec[0]+d;
                
            }
            else {
                temp = Vec[1]-Vec[0]-1;
                sum += temp;
                anchor = Vec[0] + temp;
            }
            // cout << sum << "\n";
            continue;
        }
        elif (i==size-1){
            sum += d;
            if (Vec[size-2]+d<Vec[size-1]-d){
                sum += d;
            }
            else {
                sum += Vec[size-1]-anchor-1;
            }
            // cout << sum << "\n";
            continue;
        }
        
        if (Vec[i-1]+d<Vec[i]-d){
            sum += d;
        }
        else {
            sum += Vec[i]-anchor-1;
        }

        if (Vec[i]+d<Vec[i+1]){
            sum += d;
            anchor = Vec[i]+d;
        }
        else {
            temp = Vec[i+1]-Vec[i]-1;
            sum += temp;
            anchor = Vec[i] + temp;
        }

        // cout << sum << "\n";
    }

    cout << sum + Vec.size();
}
