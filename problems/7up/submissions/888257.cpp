#include <iostream>
using namespace std;
bool hasDigitSeven(int num) {
    // Handle negative numbers by taking the absolute value
    num = std::abs(num); 
    
    // Handle the case where the number is 0
    if (num == 0) return false;

    while (num > 0) {
        if (num % 10 == 7) { // Check if the last digit is 7
            return true;
        }
        num /= 10; // Remove the last digit
    }
    return false;
}
int main(){
	long long inc, end, start;
	cin>>inc>>end>>start;
	for (int i = 0; i<end; i++){
		if (start%7==0 || hasDigitSeven(start)){
			cout<<"UP!"<<endl;
		} else {
			cout<<start<<endl;
		}
		start += inc;
	}
}