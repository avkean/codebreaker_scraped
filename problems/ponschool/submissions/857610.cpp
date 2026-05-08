#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define pii pair<ll, ll>
#define fi first
#define se second
#define elif else if
#define show(x) cout<<#x<<" is "<<x<<"\n";
#define show2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<"\n";
#define show3(x,y,z) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<"\n";
#define showarr(x) cout<<#x<<": ";for(auto &i:x)cout<<i<<" ";cout<<"\n";
typedef long long ll;
typedef unsigned long long ull;

inline ll read(){
    ll x=0,f=1;char ch=getchar();
    while(!isdigit(ch))f=(ch=='-')?-1:1,ch=getchar();
    while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

vector<ll> normalise(const vector<ll>& orivect) {
    vector<pair<ll, ll>> pairedvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        pairedvect[i] = mp(orivect[i], i);
    }
    sort(pairedvect.begin(), pairedvect.end());
    ll cnt = 0, las = pairedvect[0].fi;
    vector<ll> ansvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        if (las < pairedvect[i].fi) {
            las = pairedvect[i].fi;
            cnt++;
        }
        ansvect[pairedvect[i].se] = cnt;
    }
    return ansvect;
}

ll n, q, x;
vector<pii> oriarr;
vector<ll> arr;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    oriarr.resize(n);
    for (ll i = 0; i < n; i++) {
        cin >> q >> x;
        x--;
        oriarr[i] = mp(q, x);
    }
    arr.resize(n, 0);
    ll maxy = 0;
    ll temp = 0;
    ll temp2 = 0;
    // showarr(arr);
    for (ll i = n-1; i >= 0; i--) {
        if (oriarr[i].fi == 2) {
            if (arr[oriarr[i].se] == 0) temp2++;
            arr[oriarr[i].se]++;
            temp++;
            maxy = max(maxy, temp);
        }
        else {
            if (arr[oriarr[i].se] == 1) temp2--;
            if (arr[oriarr[i].se] > 0) {
                arr[oriarr[i].se]--;
                temp--;
            }
        }
        // show3(i, maxy, temp);
    }
    if (temp2 != 0) cout << "-1\n";
    else cout << maxy << "\n";
}

/*
- Use getline(cin, [string var]); to grab the ENTIRE string because it is safer
- "typedef" to shorten data types, ex long long -> ll
- #define to change commands
- __LINE__ shows the line of code it's currently running
- #v shows the name of the variable itself
- vector<data_type> variable_name(n, x) creates a vector of size n, all containing value x
- stable_partition(l, r, f) means that from iterator l to r, a function f will be executed. {a<ll>, b<ll>}.
* If f's value if true, the value of iterator relocated to a. else go to b. replaces the value of iterator from l to r.
- LLONG_MAX is max of long long

RUNNING INTERACTIVE PROBLEMS:
- Modes:
- In terminal:
|-- "cd [folder_name]" to transverse
|-- g++ [headerfiles] [funct files] [grader file]
|-- ./[exec file created]
- In geany (move ANY unused code in other folder out of the layer (go to the directory below, above, or its siblings)):
|-- Change `g++ -Wall -o "%e" "%f"` to `g++ -Wall -o "%e" "*.cpp"`
- In VS Code (edit tasks.json):
|-- change """-g "${file}",""" to """-g "${fileDirname}\\*.cpp","""

GCC 15.2.0 DEPENDENCY BUG (my case: Geany using gcc of MINGW MSYS2)
- "The procedure entry point clock_gettime64 could not be located in the dynamic link library": known bug in GCC 15.1.0 and 15.2.0
- Solution — Copying DLLs
- Copy dlls from "bin" to "lib\gcc\x86_64-w64-mingw32\15.2.0\":
cd C:\msys64\ucrt64\bin
copy *.dll C:\msys64\ucrt64\lib\gcc\x86_64-w64-mingw32\15.2.0\
- Article: https://medium.com/@chandanarajiv01/solved-c-code-not-compiling-in-vs-code-clock-gettime64-entry-point-not-found-error-gcc-15-2-0-b98ad83f42a2
*/
