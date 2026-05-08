#include <bits/stdc++.h>
using namespace std;
vector<int> vals[200005];
int main() {
	// your code goes here
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        vector<pair<int,int>> v(n);
        for(int i = 0; i < n; i++) 
        {
            cin>>v[i].first;
        }
        for(int i = 0; i < n; i++)
        {
            cin>>v[i].second;
            vals[v[i].first].push_back(v[i].second);
        }
        for(int i = 1; i <= n; i++) 
        {
            sort(vals[i].begin(), vals[i].end());
        }
        vector<int> ptr(n+1, 0);
        bool sorted = true;
        int prev = vals[v[0].first][ptr[v[0].first]];
        ptr[v[0].first]++;
        for(int i = 1; i < n; i++)
        {
            if(vals[v[i].first][ptr[v[i].first]] < prev) 
            {
                sorted = false;
                break;
            }
            prev = vals[v[i].first][ptr[v[i].first]];
            ptr[v[i].first]++;
        }
        
        if(sorted) cout<<"Yes";
        else cout<<"No";
        
        
        for(int i = 1; i <= n; i++) vals[i] = {};
        cout<<endl;
    }
}
