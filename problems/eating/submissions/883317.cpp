
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	int n;
    cin >> n; 
    unordered_set<string> s;

    for (int i=0;i<n;i++){
        string p,b;
        cin >> p >> b;
        string str = p+","+b;

        if (s.count(str)){
            cout<< "NO\n";
        }else{
            cout <<"YES\n";
    }

        s.insert(str);    
}
}