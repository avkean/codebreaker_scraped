#include<bits/stdc++.h>
using namespace std;
map<string,int> m;
string flip(string s, int i){
    string s1 = "";
    for (int j = 0;j<i;j++){
        s1=s1+s[j];
    }
    for (int j = s.size()-1;j>=i;j--){
        s1=s1+s[j];
    }
    return s1;
}
signed main(){
    string s1 = "";
    for (int i = 1;i<9;i++){
        s1 = to_string(i)+s1;
        m[s1] = 0;
    
    queue<pair<int,string> > q;
    q.push(make_pair(0,s1));
    while (!q.empty()){
         int a = q.front().first;
        string b = q.front().second;

        q.pop();
        if (m[b]!=a) continue;
        for (int j = 0;j<b.size()-1;j++){
            string b1 = flip(b,j);
            if (m.find(b1)==m.end() or m[b1]>a+1){
                q.push(make_pair(a+1,b1));
                m[b1] = a+1;
            }
        }
    }
    }
    int t;
    cin>>t;
    for (int t1 = 0;t1<t;t1++){
        int n;
        cin>>n;
        string s = "";
        vector<pair<int,int> > n1;

        for (int i = 0;i<n;i++){
            int c;
            cin>>c;
            n1.push_back(make_pair(c,i));

        }
        sort(n1.begin(),n1.end());
        vector<int> n2;
        n2.resize(n);
        for (int i = n-1;i>=0;i--){
            n2[n1[i].second] = i;
        }
        for (int i = 0;i<n;i++){
            s = s+to_string(n2[i]+1);
        }
        cout<<m[s]<<"\n";
    }
}
