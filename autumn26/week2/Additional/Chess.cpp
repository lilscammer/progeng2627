#include <iostream>
#include <cmath>
#include <string>

int main () {
    int x_start, y_start, x_end, y_end;
    bool valid = false;
    std::string piece;

    std::cout << "What is your piece?" << std::endl;
    std::cin >> piece;
    std::cout << "What is your starting square (in x y coordinates)?" << std::endl;
    std::cin >> x_start >> y_start;

    std::cout << "What square do you want to go to (in x y coordinates)?" << std::endl;
    std::cin >> x_end >> y_end;

    //split the code into multiple lines for readibility
    // and make the lower bound on the left, and the direction of the signs the same way.
    // add a condition which checks if the piece stays on the same square
    if (0 < x_start  && x_start < 9 && 
        0 < y_start && y_start < 9 && 
        0 < x_end && x_end < 9 && 
        0 < y_end && y_end < 9 && 
        ((x_start != x_end) || (y_start != y_end))) {

        if (piece == "knight") {
            // if x value changes by 1, does the y value change by 2?
            if (abs (x_start - x_end) == 1 && abs (y_start - y_end) == 2) {
                valid = true;
            }

            // or if x value changes by 2, does x value change by 1?
            // I CAN CRUSH 2 CONSECUTIVE IFS INTO AN "AND" STATEMENT
            else if (abs (x_start - x_end) == 2 && abs (y_start - y_end) == 1) {
                valid = true;
            }
        }

        else if (piece == "bishop") {
            // does the change in x = change in y?
            if (abs (x_start - x_end) == abs (y_start - y_end)) {
                valid = true;
            }
        }

        else if (piece == "rook") {
            //if the x value or the y value remains the same
            if ((x_start == x_end) || (y_start == y_end)){
                // Originally I did != which does the same thing as XOR because I just need one of them to be true
                // then I changed it to OR because I added the "not on same square" condition to the top
                valid = true;
            }  
        }

        else if (piece == "queen") {
            // does it behave like a bishop or a rook?
            if (abs (x_start - x_end) == abs (y_start - y_end)) {
                valid = true;
            }
            else if ((x_start == x_end) || (y_start == y_end)){
                valid = true;
            }  
        }  
        
        // does the king only move a maximum of 1 square in either the x or y? and not remain on the same square?
        else if (piece == "king") {
            if (abs (x_start - x_end) < 2 && abs (y_start - y_end) < 2) {
                valid = true;

            }
        }
    }
    
    if (valid){
        std::cout << "This is a valid move" << std::endl;
    }
    else {
        std::cout << "This is NOT a valid move" << std::endl;
    }

}