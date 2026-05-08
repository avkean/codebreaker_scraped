// Source: https://usaco.guide/general/io


    #include <bits/stdc++.h>
using namespace std;

int main() {
    string moves;
    cin >> moves;  

    int countU = 0, countD = 0, countL = 0, countR = 0;

    for (char c : moves) {
        if (c == 'U') countU++;
        else if (c == 'D') countD++;
        else if (c == 'L') countL++;
        else if (c == 'R') countR++;
    }

    if(
        (countU+countD+countL+countR)%2==1
    ){
        cout<<-1;
    }
    else{
        cout<<(abs(countU-countD)+abs(countL-countR))/2;
    }

}
