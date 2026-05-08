#include <bits/stdc++.h>
using namespace std;
int a[105];
int main() {
	// your code goes here
    int n;
    cin>>n;
    for(int i = 1; i <= n; i++) cin>>a[i];
    
    
    int cnt = 0;
    vector<int> v;
    for(int i = 0; i < n; i++)
    {
        for(int j = 1; j < n; j++)
        {
            if(a[j] > a[j+1])
            {
                cnt++;
                v.push_back(j);
                swap(a[j], a[j+1]);
            }
        }
    }
    
    cout<<cnt<<endl;
    for(int i = 0; i < v.size(); i++) cout<<v[i]<<endl;
}
