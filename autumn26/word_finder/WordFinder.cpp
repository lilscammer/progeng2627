#include <iostream>
#include <vector>
#include <string>

// gets row n from grid
std::vector<char> get_row (const std::vector<std::string>& grid, int n) {
    std::vector<char> row;
    for (int i = 0; i < grid[n].size(); i++) {
        row.push_back(grid[n][i]);
    }

    return row;
}

// gets column n from grid
std::vector<char> get_column (const std::vector<std::string>& grid, int n) {
    std::vector<char> column;
    for (int i = 0; i < grid.size(); i++) {
        column.push_back(grid[i][n]);
    }

    return column;
}

// checks for a word in the provided line
bool check_line (const std::vector<char>& line, 
    const std::string& word, 
    int& found_start
) {
    
    int line_index = 0;
    int word_index = 0;
    while (line_index < line.size()) {
        if (word[word_index] == line[line_index]) {
            word_index++;
            line_index++;
        }
        else {
            line_index = line_index - word_index + 1;
            word_index = 0;
            // jumps back to the letter after the failure
        }

        if (word_index == word.size()) {
            found_start = line_index - word.size();
            return true;
        }
    }
   
    return false;
}

bool check_horizontal (const std::vector<std::string>& grid, std::string word, std::vector<std::string>& solution) {
    // runs through every row of the grid
    for (int i = 0; i < grid.size(); i++) {
        int start;
        std::vector<char> row = get_row(grid, i);

        // checks the row. if present, edit solution to include word
        if (check_line (row, word, start)) {
            for (int j = 0; j < word.size(); j++) {
                solution[i][start + j] = word[j];
            }
            return true;
        }
    }
    return false;
}

bool check_vertical (const std::vector<std::string>& grid, std::string word, std::vector<std::string>& solution) {
    // runs through every column of the grid
    for (int i = 0; i < grid[0].size(); i++) {
        int start;
        std::vector<char> column = get_column(grid, i);

        // checks the column. if present, edit solution to include word
        if (check_line (column, word, start)) {
            for (int j = 0; j < word.size(); j++) {
                solution[start + j][i] = word[j];
            }
            return true;
        }
    }
    return false;
}

void find_words (
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    // generates a grid of same dimensions as "grid", for "solution". made purely of '#'
    std::string temp;
    for (int i = 0; i < grid[0].size(); i++) {
        temp.push_back('#');
    } 
    for (int j = 0; j < grid.size(); j++) {
        solution.push_back(temp);
    }
 
    for (int i = 0; i < words.size(); i++) {   
    // checks horizontal and vertical for word. if not present added to vector
        if (check_horizontal(grid, words[i], solution)) {
            
        }
        else if (check_vertical (grid, words[i], solution)) {

        }
        else {
            not_found.push_back(words[i]);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}