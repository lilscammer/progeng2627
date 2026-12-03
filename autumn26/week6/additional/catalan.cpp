#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>

unsigned long catalan_n (const std::vector<unsigned long>& list, int n) {
    unsigned long output = 0;

    for (int i = 0; i < n; i++) {
        int j = n - i - 1;

        output = output + (list[i] * list[j]);
    }

    return output;

}

std::vector<unsigned long> catalan_numbers(int n) {
    std::vector<unsigned long> list {1};

    for (int i = 1; i < n + 1; i++) {
        list.push_back (catalan_n(list, i));
    }

    return list;

}

std::vector<int> operator_count (const std::vector<std::string>& expression_v) {
    std::vector<int> count;
    std::string s;
    char c;

    for (int i = 0; i < expression_v.size(); i++) {
        int increment = 0;
        s = expression_v[i];
        for (int j = 0; j < s.size(); j++) {
            c = s[j];
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                increment++;
            }
        }
        count.push_back(increment);
    }

    return count;

}

int max (const std::vector<int> count) {
    int max = 0;
    for (int i = 0; i < count.size(); i++) {
        if (count[i] > max) {
            max = count[i];
        }
    }

    return max;

}

int main() {
    std::ifstream expression;
    std::ofstream expression_counts;
    std::vector<std::string> expression_v;
    std::vector<unsigned long> catalan;
    std::vector<int> count;
    std::string temp;

    expression.open("expression.txt");
    if (!expression.is_open()) {
        std::cout << "Error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    while (expression >> temp) {
        expression_v.push_back(temp);
    }
    expression.close();

    count = operator_count(expression_v);
    catalan = catalan_numbers(max(count));

    expression_counts.open ("expression_counts.txt");
    for (int i = 0; i < expression_v.size(); i++) {
        expression_counts << expression_v[i] << "\t" << catalan[count[i]] << std::endl;
    }

    return 0;
}