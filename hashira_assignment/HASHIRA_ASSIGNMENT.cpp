#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include "json.hpp"
#include <fstream>

using json = nlohmann::json;
using namespace std;

class PolynomialSolver {
private:
    // Convert single digit/char to decimal value
    int charToDecimal(char c) {
        if (c >= '0' && c <= '9') {
            return c - '0';
        }
        if (c >= 'a' && c <= 'f') {
            return 10 + (c - 'a');
        }
        return -1;
    }

    // Convert number from any base to decimal
    long long convertToDecimal(string value, int base) {
        long long decimal = 0;
        long long power = 1;
        
        for (int i = value.length() - 1; i >= 0; i--) {
            decimal += charToDecimal(value[i]) * power;
            power *= base;
        }
        return decimal;
    }

public:
    vector<long long> solveCoefficients(const json& input) {
        int n = input["keys"]["n"];
        int k = input["keys"]["k"];
        vector<long long> roots;

        // Convert all roots to decimal
        for (int i = 1; i <= n; i++) {
            string key = to_string(i);
            if (input.contains(key)) {
                int base = stoi(input[key]["base"].get<string>());
                string value = input[key]["value"];
                roots.push_back(convertToDecimal(value, base));
            }
        }

        // We only need k roots to find the coefficients
        roots.resize(k);
        
        // Calculate coefficients using Vieta's formulas
        vector<long long> coeffs(k, 0);
        coeffs[0] = 1;  // Leading coefficient is always 1

        // Calculate elementary symmetric polynomials
        for (int i = 0; i < k; i++) {
            for (int j = min(i, k-1); j >= 1; j--) {
                coeffs[j] = coeffs[j - 1] - coeffs[j] * roots[i];
            }
            coeffs[0] = -coeffs[0] * roots[i];
        }

        return coeffs;
    }
};


int main() {
    try {
        // Test Case 1
        cout << "Test Case 1:\n";
        ifstream file1("testcase1.json");
        json input1;
        file1 >> input1;

        PolynomialSolver solver;
        vector<long long> coefficients1 = solver.solveCoefficients(input1);
        
        cout << "Output for TestCase - 1:\n";
        for (long long coeff : coefficients1) {
            cout << coeff << " ";
        }
        cout << "\n\n";

        // Test Case 2
        cout << "Test Case 2:\n";
        ifstream file2("testcase2.json");
        json input2;
        file2 >> input2;

        vector<long long> coefficients2 = solver.solveCoefficients(input2);
        
        cout << "Output for TestCase - 2:\n";
        for (long long coeff : coefficients2) {
            cout << coeff << " ";
        }
        cout << endl;

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}