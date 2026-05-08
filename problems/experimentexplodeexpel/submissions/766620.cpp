#include <iostream>
#include <string>

using namespace std;

// Function to calculate N mod M where N is a very large number represented as a string
long long modLargeNumber(const string& N, long long M) {
    long long remainder = 0;
    for (char digit : N) {
        remainder = (remainder * 10 + (digit - '0')) % M;
    }
    return remainder;
}

int main() {
    string N;
    int TC;
    
    // Read N and TC
    cin >> N >> TC;
	
	long long result = modLargeNumber(N, 3628800);

    // Process each Mi
    for (int i = 0; i < TC; ++i) {
        long long Mi;
        cin >> Mi;
        
        cout << result % Mi << endl;
    }

    return 0;
}