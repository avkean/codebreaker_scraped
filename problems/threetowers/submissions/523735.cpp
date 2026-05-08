// the reference is intentional
#include <bits/stdc++.h>
using namespace std;
main() {
    int n; string S; cin >> n >> S;
    int ans = 0;
    S += '0';
    for(int pb=-1,ps=-1,pc=-1,i=0;i<=n;i++) {
        if(S[i]=='B'||S[i]=='0') {
            int c=0, s=0;
            for(int j=pb+1;j<i;j++) (S[j]=='C'?c:s)++;
            ans=max(ans,c+s-(c==s));
            pb=i;
        }
        if(S[i]=='S'||S[i]=='0') {
            int c=0, b=0;
            for(int j=ps+1;j<i;j++) (S[j]=='C'?c:b)++;
            ans=max(ans,c+b-(c==b));
            ps=i;
        }
        if(S[i]=='C'||S[i]=='0') {
            int b=0, s=0;
            for(int j=pc+1;j<i;j++) (S[j]=='B'?b:s)++;
            ans=max(ans,b+s-(b==s));
            pc=i;
        }
    }
    for(int i=0;i<3;i++) {
        int b = 0, s = 0, c = 0;
        for(int j=i;j<n;j++) {
            b += (S[j]=='B');
            s += (S[j]=='S');
            c += (S[j]=='C');
            if((b!=s||!b)&&(s!=c||!s)&&(c!=b||!c)) ans=max(ans,j-i+1);
        }
    }
    for(int i=n-1;i>n-4;i--) {
        int b = 0, s = 0, c = 0;
        for(int j=i;j>=0;j--) {
            b += (S[j]=='B');
            s += (S[j]=='S');
            c += (S[j]=='C');
            if((b!=s||!b)&&(s!=c||!s)&&(c!=b||!c)) ans=max(ans,i-j+1);
        }
    }
    cout << ans;
}