#include <iostream>
#include <cstring>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <cmath>
#include <cctype>
#include <vector>
#include <utility>
#include <string_view>
#include <array>
#include <functional>
#include <map>
#include <tuple>
#include <string>
#include <queue>
using namespace std;
long long number_of_product(vector <long long> a, int N, long long current__time)
{
    long long P = 0;
    for (int i = 0; i < N; i++)
    {
        P += floor(current__time/a[i]);
    }
    return P;
}
int main(){
    int N;
    long long K;
    cin >> N >> K;
    vector <long long> a(N);
    long long current_time = 0;
    long long chosen_time;
    long long rate_of_increase = 1;
    for (int i = 0; i < N; i++)
    {
        cin >> a[i];
    }
    do
    {
        rate_of_increase *= 10;
    } while(number_of_product(a, N, rate_of_increase) < K);
    rate_of_increase /= 10;
    bool completed = false;
    bool completed_loop = false;
    long long lower_end;
    long long upper_end;
    long long lower_result;
    long long upper_result;
    long long result;
    do
    {
        completed_loop = false;
        lower_end = 0;
        upper_end = 10 * rate_of_increase;
        do
        {
            lower_result = lower_end + current_time;
            upper_result = upper_end + current_time;
            if (number_of_product(a , N, lower_result) >= K)
            {
                current_time = lower_result - rate_of_increase;
                completed_loop = true;
            }
            else
            {
                lower_end += rate_of_increase;
            }
            if (number_of_product(a , N, upper_result) < K)
            {
                current_time = upper_result;
                completed_loop = true;
            }
            else
            {
                upper_end -= rate_of_increase;
            }
        } while (completed_loop == false);
        
        if (rate_of_increase != 1)
        {
            rate_of_increase /= 10;
        }
        else
        {
            current_time += 1;
            completed = true;
        }
    } while (completed == false);
    cout << current_time << "\n";
}