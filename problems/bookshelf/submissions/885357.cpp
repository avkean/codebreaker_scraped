#include <bits/stdc++.h>
using namespace std;

int main() {
	int n;
    cin>> n;
    unordered_map<int,int> dsk;
    // <id,position> position as indicated by L and R
    // why we put postion as value because we can directly minus 
    // 0,-1

    //innitially nothing in the map
    int L=0;
    int R=-1;

    for (int i=0;i<n;i++){
        string s;
        cin >> s;

        if(s=="1"){ //input the to left side
            int k;
            cin >> k;
            L--;
            dsk[k]=L;
        }else if(s=="2"){
            int k;
            cin >> k;
            R++;
            dsk[k]=R;
        }else if(s=="3"){
            L++;
        }else if(s=="4"){
            R--;
        }else if(s=="5"){
            // n th book from the left
            // we use its postion - L(the left most)
            int k;
            cin >> k;
            cout << dsk[k]-L+1<<endl;
            
        }else if(s=="6"){
            // n th book from the right
            int k;
            cin >> k;
            cout << R-dsk[k]+1<<endl;
        }
    }
    
}