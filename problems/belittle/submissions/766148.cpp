#include <bits/stdc++.h>
using namespace std;
#define ll long long



int main(){
    
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, Q;
    cin >> N >> Q;
    
    vector<ll> numbers(N);
    vector<ll> prefix_min(N);
    vector<ll> prefix_max(N);
    vector<ll> suffix_min(N);
    vector<ll> suffix_max(N);
    
    
    for (int i = 0; i < N; i++){
        cin >> numbers[i];
        
    }


    prefix_min[0] = numbers[0];
    prefix_max[0] = numbers[0];

    for (int i = 1; i < N; i++){
        prefix_min[i] = min(numbers[i], prefix_min[i-1]);
        prefix_max[i] = max(numbers[i], prefix_max[i-1]);
    }

    suffix_min[N-1] = numbers[N-1];
    suffix_max[N-1] = numbers[N-1];



    for (int i = N - 2; i >= 0; i--){
        suffix_min[i] = min(numbers[i], suffix_min[i+1]);
        suffix_max[i] = max(numbers[i], suffix_max[i+1]);
    }





    for (int i = 0; i < Q; i++){
        ll S, L, R;
        cin >> S >> L >> R;
        L += prefix_min[S - 1] * prefix_max[S - 1];
        R += suffix_min[S + 1] * suffix_max[S + 1];


        cout << min(L, R) << '\n';
        
    }
}