#include <bits/stdc++.h>
#define int long long
using namespace std;

int reverseNum(int x){
    int r = 0;
    while (x > 0){
        r = r * 10 + (x % 10);
        x /= 10;
    }
    return r;
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, count = 0;
    string k;
    cin >> n >> k;
    for (int i = 0; i < k.size() / 2; i++){
        if (k[k.size() - 1] == '0'){
            cout << 0;
            return 0;
        } else if (k[i] > k[k.size() - 1 - i]){
            cout << 0;
            return 0;
        } else if (k[i] < k[k.size() - 1 - i]){
            break;
        }
    }
    string oldk = k;
    while (true){
        if (stoll(k) > n) break;
        count++;
        k.push_back('0');
    }
    k = oldk;
    reverse(k.begin(), k.end());
	if (k == oldk){
		cout << count;
		return 0;
	}
    while (true){
        if (stoll(k) > n) break;
        count++;
        k.push_back('0');
    }
    cout << count;
    
    return 0;
}