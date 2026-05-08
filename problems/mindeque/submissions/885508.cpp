#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
	int a,c,d=0;
	deque<int> b;
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin >> a;
	for(int i = 0; i < a; i++){
		cin >> c;
		if(c == 1){
			cin >> c;
            if(c == 0){
                d++;
            }
			b.push_back(c);
		}else if(c == 2){
            if(b.back() == 0){
                d--;
            }
			b.pop_back();
		}else if(c == 3){
			cin >> c;
            if(c == 0){
                d++;
            }
			b.push_front(c);
		}else if(c == 4){
            if(b.front() == 0){
                d--;
            }
			b.pop_front();
		}else if(c == 5){
			if(d > 0){
                cout << 0 << "\n";
            }else{
                cout << 1 << "\n";
            }
        }
	}
}

