#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>      // for std::isspace, std::tolower
#include <sstream>

using namespace std;

// trim whitespace from both ends
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return "";

    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

// remove all whitespace and parentheses, make lowercase
string normalize(const string& s) {
    string result;
    result.reserve(s.size());

    for (char ch : s) {
        if (!isspace(static_cast<unsigned char>(ch)) && ch != '(' && ch != ')') {
            result += tolower(static_cast<unsigned char>(ch));
        }
    }
    return result;
}

// split them by '*' and normalize each factor
vector<string> split_and_normalize_factors(const string& expr) {
    vector<string> factors;
    stringstream ss(expr);
    string token;

    while (getline(ss, token, '*')) {
        string cleaned = normalize(token);
        if (!cleaned.empty()) {
            factors.push_back(cleaned);
        }
    }
    return factors;
}

string join_factors(const vector<string>& factors, const string& sep = " * ") {
    if (factors.empty()) return "1";

    string result = factors[0];
    for (size_t i = 1; i < factors.size(); ++i) {
        result += sep + factors[i];
    }
    return result;
}

int main() {
    string full_formula;
    cout << "Enter formula (e.g. R = (rho * L) / A): ";
    getline(cin, full_formula);

    string target;
    cout << "Variable to isolate: ";
    cin >> target;
    cin.ignore();  // consume newline after cin >>

    // normalize target for comparison
    string target_norm = normalize(target);
    if (target_norm.empty()) {
        cout << "Invalid variable name.\n";
        return 1;
    }

    size_t eq_pos = full_formula.find('=');
    if (eq_pos == string::npos) {
        cout << "Formula must contain '=' sign.\n";
        return 1;
    }

    string left_side  = trim(full_formula.substr(0, eq_pos));
    string right_side = trim(full_formula.substr(eq_pos + 1));

    string left_norm  = normalize(left_side);
    string right_norm = normalize(right_side);

    // early exit target is already on left
    if (left_norm == target_norm) {
        cout << target << " = " << right_side << "\n";
        return 0;
    }

    // find division (only supported though)
    size_t div_pos = right_side.find('/');
    string numerator_str   = right_side;
    string denominator_str = "1";

    if (div_pos != string::npos) {
        numerator_str   = trim(right_side.substr(0, div_pos));
        denominator_str = trim(right_side.substr(div_pos + 1));
    }

    // get normalized factors
    auto num_factors = split_and_normalize_factors(numerator_str);
    auto den_factors = split_and_normalize_factors(denominator_str);

    // in numerator
    auto it_num = find(num_factors.begin(), num_factors.end(), target_norm);
    if (it_num != num_factors.end()) {
        num_factors.erase(it_num);

        cout << target << " = " << left_side;

        if (!den_factors.empty()) {
            cout << " * (" << join_factors(den_factors) << ")";
        }

        if (!num_factors.empty()) {
            cout << " / (" << join_factors(num_factors) << ")";
        }

        cout << "\n";
        return 0;
    }

    // target in denominator
    auto it_den = find(den_factors.begin(), den_factors.end(), target_norm);
    if (it_den != den_factors.end()) {
        den_factors.erase(it_den);

        cout << target << " = (" << numerator_str << ")";

        if (!den_factors.empty()) {
            cout << " / (" << join_factors(den_factors) << ")";
        }

        cout << " / " << left_side << "\n";
        return 0;
    }

    cout << "Variable '" << target << "' not found in the formula.\n";
    return 1;
}
