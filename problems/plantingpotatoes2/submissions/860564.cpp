#include <iostream>
int main(){
	long long a,b;
	std::cin >> a >> b;
	std::cout << (((a*(a+1)/2)%1000000007)*b)%1000000007;
}