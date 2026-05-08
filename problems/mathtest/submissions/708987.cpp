#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

// Function to convert number to words
string numToWords(long long num) {
    if (num == 0) return "Zero";

    string below20[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
                        "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
    string tens[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
    string thousands[] = {"", "Thousand", "Million", "Billion"};

    string result = "";

    auto helper = [&](long long n) -> string {
        string res = "";
        if (n >= 100) {
            res += below20[n / 100] + " Hundred ";
            n %= 100;
        }
        if (n >= 20) {
            res += tens[n / 10] + " ";
            n %= 10;
        }
        if (n > 0) {
            res += below20[n] + " ";
        }
        return res;
    };

    int i = 0;
    while (num > 0) {
        if (num % 1000 != 0) {
            result = helper(num % 1000) + (thousands[i].empty() ? "" : thousands[i] + " ") + result;
        }
        num /= 1000;
        i++;
    }

    // Remove trailing space and fix capitalization
    if (!result.empty() && result.back() == ' ')
        result.pop_back();

    // Lowercase all letters, capitalize first
    for (int j = 0; j < result.size(); ++j) {
        result[j] = tolower(result[j]);
    }
    if (!result.empty())
        result[0] = toupper(result[0]);

    return result;
}

// Sieve to generate primes up to a certain limit
vector<int> generatePrimes(int limit) {
    vector<bool> isPrime(limit + 1, true);
    vector<int> primes;
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i <= limit; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= limit; j += i)
                isPrime[j] = false;
        }
    }
    return primes;
}

int main() {
    int N, S;
    cin >> N >> S;

    // Upper bound for sieve - slightly conservative estimate for 100,000th prime
    vector<int> primes = generatePrimes(1500000);

    int nthPrime = primes[N - 1];
    string correctAnswer = numToWords(nthPrime);

    cin.ignore(); // To ignore newline after integer input

    for (int i = 0; i < S; ++i) {
        string studentAnswer;
        getline(cin, studentAnswer);

        if (studentAnswer == correctAnswer) {
            cout << "Correct!" << endl;
        } else {
            cout << "Wrong!" << endl;
        }
    }

    return 0;
}