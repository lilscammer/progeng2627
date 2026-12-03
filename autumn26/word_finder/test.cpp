#include <iostream>
#include <vector>
#include <string>

bool check_line (const std::vector<char>& line, std::string word, int& found_start, int& found_end) {
    bool found = false;
    int line_len = line.size();
    int word_len = word.size(); 
    
    int g = 0;
    int w = 0;
    while (!found && g < line_len) {
        if (word[w] == line[g]) {
            w++;
            g++;
        }
        else {
            g = g - w + 1;
            w = 0;
            // jumps back to the letter after the first failure
        }

        if (w == word_len) {
            found = true;
        }
    }
    if (found) {
        found_end = g - 1;
        found_start = g - word_len;
    }     

    return found;
}

int main () {
    std::vector<char> line {'a', 'a', 'p', 'p', 'l', 'e', 'x'};
    
    std::string word = "apple";
    int row = 3, found_start, found_end;
    bool found = check_line (line, word, found_start, found_end);

    std::cout << found << ", " << found_start << ", " << found_end << std::endl;
}