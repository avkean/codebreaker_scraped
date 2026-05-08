#include <iostream>
#include <vector>
#include <algorithm>
#define int long long 
using namespace std;
main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,k;
    cin>>n>>k;
    k--;
    string s;
    cin>>s;
    int arr[n];
    int alpha[26]={0};
    int c=0;
    for (int i=0;i<n;i++){
        if (!alpha[s[i]-'a']) alpha[s[i]-'a']=++c;
        arr[i] = alpha[s[i]-'a'];
    }
    vector<int> lst;
    int counter = c-1;
    while (k){
        lst.push_back(k%(26-counter));
        k/=(26-counter);
        counter--;
    }
    
    while (lst.size()!=c) lst.push_back(0);
    reverse(lst.begin(),lst.end());
    
    bool flag[26] = {0};
    int ans[26] = {0};
    for (int i=0;i<lst.size();i++){
        int count = 0;
        int j=0;
        while (flag[j] || count<lst[i]){
            if (!flag[j]) count++;
            j++;
        }
        flag[j] = 1;
        ans[i] = j;
    }

    for (int i=0;i<n;i++){
        cout << (char)('a'+ ans[arr[i]-1]);
    }



}