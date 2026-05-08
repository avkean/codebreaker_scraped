#define local
#ifndef local
#include ""
#endif
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;

#define int unsigned long long
#define fi first
#define se second
#define pb push_back
#define mp make_pair

typedef pair<int, int> ii;
typedef pair<ii, int> iii;
typedef pair<ii, ii> iiii;

const int N = 3e5 + 5;

const int oo = 1e18 + 7, mod = 1e9 + 7;

int n, k;

string ask(int n, int k, vector<int> options){
    //cout << n << " " << k << " ";
    //for(auto it : options) cout << it << " ";
    //cout << "\n";
    if(k < 0 || k >= (1LL << n)) return "";
    if(!n) return "";
    if(options.size() == 1){
        int total = 0;
		for(int i = 0; i < n; i++) total = (total * 10 + options[0]) % (1LL << n);
        if(total != k) return "";
        string s;
        for(int i = 0; i < n; i++) s += char(48 + options[0]);
        return s;
    }
	//assert(0);
    bool ck0 = 0, ck1 = 0;
    for(auto it : options){
        ck0 |= (!(it % 2));
        ck1 |= ((it % 2));
    }
    //cout << ck0 << " " << ck1 << "\n";
    if(ck0 & ck1){
        int num0 = 0, num1 = 0;
        for(auto it : options){
            if(!(it % 2)) num0 = it;
            else num1 = it;
        }
        int pw = min(num0, num1), total = 0;
        string s;
        for(int i = 0; i < n; i++){
            total = (total * 10 + min(num0, num1)) % (1LL << n);
            s += char(48 + min(num0, num1));
        }
        k = (k + (1LL << n) - total) % (1LL << n);
        //cout << k << "\n";
        pw = 1;
        for(int i = 0; i < n; i++){
			int temp = (max(num0, num1) - min(num0, num1)) * pw;
            pw = (pw * 10) % (1LL << n);
            temp %= (1LL << n);
            if(k & (1LL << i)){
                //k = (k - temp) % (1LL << n);
                k = (k + (1LL << n) - temp) % (1LL << n);
                s[i] = char(48 + max(num0, num1));
            }
        }
        //cout << k << "\n";
        return s;
    }   
    else if(ck0){
        if(k & 1) return "";
        for(int i = 0; i < options.size(); i++) options[i] /= 2;
        string t1 = ask(n, k/2, options), t2 = ask(n, k/2 + (1LL << (n - 1)), options);
        if(t1.length()){
            for(int i = 0; i < t1.length(); i++) t1[i] = char(48 + ((t1[i] - '0') * 2));
            return t1;
        }
        else if(t2.length()){
            for(int i = 0; i < t2.length(); i++) t2[i] = char(48 + ((t2[i] - '0') * 2));
            return t2;
        }
        return "";
    }
    else{
		if(!(k & 1)) return "";
        for(int i = 0; i < options.size(); i++) options[i]--;
        //string t = ask(n, (k + 1) % (1LL << n), options);
		int tol = 0;
	 	for(int i = 0; i < n; i++) tol = (tol * 10 + 1) % (1LL << n);
		string t = ask(n, (k + (1LL << n) - tol) % (1LL << n), options);
        if(!t.length()) return "";
        for(int i = 0; i < t.length(); i++) t[i]++;
        return t;
    }
}

#ifdef local
void process(){
    //return;
    cin >> n >> k;
    long long x;
    cin >> x;
    //cout << n << " " << k << " " << x << "\n";
    vector<int> a;
	a.clear();
    while(x != 0){
        //cout << x << "\n";
        int y;
        cin >> y;
        a.pb(y);
        x--;
    }
    //return;
    string temp = ask(n, k, a);
    reverse(temp.begin(), temp.end());
    //cout << "OK\n";
    //return;
    if(!temp.length()) cout << -1 << "\n";
    else{
        /*
        assert(temp.length() == n);
        int sum = 0;
        for(int i = 0; i < n; i++) sum = (sum * 10 + (temp[i] - '0')) % (1LL << n);
        //cout << sum << "\n";
        assert(sum == k);*/
        cout << temp << "\n";
    }
}

signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
    //freopen("kek.inp", "r", stdin);
    //freopen("kek.out", "w", stdout);
    long long t;
    cin >> t;
    //cout << t << "\n";
    while(t--) process();
}
#endif
