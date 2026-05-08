#include <iostream>
#include <list>
#include <algorithm>
using namespace std;
int main()
{
	
	
	long long n, d, a, b, area;
	cin >> n;
	list <long long> number;
	for(long long h=0; h<n; h++){
		cin >> d;
		number.push_back(d);
		
	}
	auto it = max_element(number.begin(), number.end());

	a = *it;

	number.erase(it);
	b=*max_element(number.begin(), number.end());
	area= a*b;
	cout << area;
	
	

	
	return 0;			
}