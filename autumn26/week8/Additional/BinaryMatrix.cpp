#include <iostream>
#include <vector>
#include <cmath>

void next_binary(std::vector<int>& number) {
    int carry = 1;
    
    for (int i = number.size() - 1; i >= 0; i--) {
        int sum = number[i] + carry;

        if (sum == 2) {
            carry = 1;
        }
        else {
            carry = 0;
        }
        
        number[i] = sum % 2;
    }
}

bool rows_in_order(const std::vector<std::vector<int>>& input, int& index) {
    std::vector<int> check, reset_detection;
    // gets me a string of 0s that is the same width as the binary numbers
    for (int i = 0; i < input[0].size(); i++) {
        check.push_back(0);
    }
    // creates reset detection. if check == reset_detection again, then we know there was a problem. 
    reset_detection = check;

    // this doesn't work if 2 consecutive inputs are the same as each other 
    for (int i = 0; i < input.size(); i++) {
        while (check != input[i]) {
            next_binary(check);
            if (check == reset_detection) {
                index = i; // I disagree with where they call the "wrong row", so my result will always be 1 more than theirs
                return false;
            }
        }
    }
    
    index = -1;
    return true;

}

int largest_gap (const std::vector<std::vector<int>>& input) {
    std::vector<int> check = input[0];

    int max_count = 0;

    for (int i = 0; i < input.size(); i++) {
        int counter = 0;
        while (check != input[i]) {
            next_binary(check);
            counter++;
        }
        if (counter > max_count) {
            max_count = counter;
        }
    }

    return max_count - 1;
}

int main() {
    std::vector<std::vector<int>> matrix = {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0}

    };

    int gap = largest_gap(matrix);

    std::cout << "Largest gap: " << gap << std::endl;

    return 0;
}