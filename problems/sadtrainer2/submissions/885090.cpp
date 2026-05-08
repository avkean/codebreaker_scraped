#include <bits/stdc++.h>
using namespace std;

#ifdef _WIN32
    #define getchar_unlocked _getchar_nolock
#endif

inline int readInt() {
    int x = 0;
    char c = getchar_unlocked();
    while (c < '0' || c > '9') {
        if (c == EOF) return -1;
        c = getchar_unlocked();
    }
    while (c >= '0' && c <= '9') {
        x = (x << 3) + (x << 1) + (c - '0');
        c = getchar_unlocked();
    }
    return x;
}

int main(){
	int N = readInt();
	int Q = readInt();
	int search[N];
	
	for(int i=0;i<N;i++)
	  search[i] = readInt();
	  
	sort(search,search + N,[](int a, int b){
		return a < b;
		});
	
	string out;
    out.reserve(Q * 4);
	
	while(Q--){
		int x = readInt();
		if(binary_search(search,search + N,x))
			//cout << "Yes" << "\n";
			//fastPrintString("Yes \n");
			//printf("Yes\n");
			out += "Yes\n";
		else
			//cout << "No" << "\n";
			//fastPrintString("No \n");		
			//printf("No\n");
			out += "No\n";
	}
	fwrite(out.c_str(), 1, out.size(), stdout);
	return 0;
}
