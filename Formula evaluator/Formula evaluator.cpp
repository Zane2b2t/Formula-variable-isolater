#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;


    auto trim = [](string& s) {
        s.erase(remove_if(s.begin(), s.end(), ::isspace), s.end());
        };

    string trimz(const string& s) {
        string result;
        for (char c : s) {
            if (!isspace(c) && c != '(' && c != ')') {
                result.push_back(c);
            }
        }
        return result;
    }
    vector<string> splitFactors(const string & expr) {
        vector<string> parts;
        string token;
        stringstream ss(expr);
        while (getline(ss, token, '*')) {
            if (!token.empty()) parts.push_back(token);
        }
        return parts;
    }
    //TODO: make it not case sensitive 
    int main() {
        auto trim = [](string& s) {
            s.erase(remove_if(s.begin(), s.end(), ::isspace), s.end());
            };
        string formula;
        cout << "Enter a formula (e.g., R = (rho * L) / A):" << endl;
        getline(cin, formula);

        string target;
        cout << "Which variable do you want to isolate? ";
        cin >> target;

        size_t eqPos = formula.find('=');
        if (eqPos == string::npos) {
            cout << "Invalid formula." << endl;
            return 0;
        }

        string left = trimz(formula.substr(0, eqPos));
        string right = trimz(formula.substr(eqPos + 1));

        if (left == target) {
            cout << target << " = " << right << endl;
            return 0;
        }

        string numerator = right, denominator = "1";
        size_t divPos = right.find('/');
        if (divPos != string::npos) {
            numerator = right.substr(0, divPos);
            denominator = right.substr(divPos + 1);
        }

        numerator = trimz(numerator);
        denominator = trimz(denominator);

        vector<string> numFactors = splitFactors(numerator);
        vector<string> denFactors = splitFactors(denominator);

        auto it = find(numFactors.begin(), numFactors.end(), target);
        if (it != numFactors.end()) {
            numFactors.erase(it);
            cout << target << " = (" << left << " * " << denominator << ")";
            if (!numFactors.empty()) {
                cout << " / (";
                for (size_t i = 0; i < numFactors.size(); i++) {
                    if (i > 0) cout << " * ";
                    cout << numFactors[i];
                }
                cout << ")";
            }
            cout << endl;
            return 0;
        }

        it = find(denFactors.begin(), denFactors.end(), target);
        if (it != denFactors.end()) {
            denFactors.erase(it);
            cout << target << " = (" << numerator << ")";
            if (!denFactors.empty()) {
                cout << " / (";
                for (size_t i = 0; i < denFactors.size(); i++) {
                    if (i > 0) cout << " * ";
                    cout << denFactors[i];
                }
                cout << ")";
            }
            cout << " / " << left << endl;
            return 0;
        }

        cout << "Variable not found." << endl;
        return 0;
    }
