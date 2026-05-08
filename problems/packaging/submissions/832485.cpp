#include <bits/stdc++.h>
using namespace std;
#define int long long //(for interactives remove this)
#define endl '\n'
#define inf (int)1e10
#define pb push_back
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define show4(x,y,z,a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define show_vec(a) for(auto &x:a)cerr<<x<<' ';cerr<<endl;

signed main(){
    cin.tie(0); ios_base::sync_with_stdio(0);
    int N,k,count=0; cin>>N>>k;
    int arr[k];
    deque<int> pee;
    for(int i=0; i<k; i++){arr[i]=0;}
    for(int i=0; i<N; i++){
        int a; cin>>a;
        arr[a%k]++;
        count+=floor(a/k);
    }
    for(int i=1; i<k; i++){
        for(int j=k-i; j<k; j++){
            if(arr[i]==0){
                break;
            }
            if(j==i&&arr[i]>1){
                // because this condition is only met when 2i>=k, it is safe to assume that floor(2i/k)=1
                //cout<<i<<" pee "<<j<<endl;
                count+=floor(arr[i]/2);
                arr[i]%=2;
            }
            while(arr[j]>0 and arr[i]>0 and j!=i){
                count+=floor((i+j)/k);
                //cout<<i<<" "<<j<<endl;
                arr[i]--;
                arr[j]--;
            }
        }
    }
    cout<<count;
    return 0;
}