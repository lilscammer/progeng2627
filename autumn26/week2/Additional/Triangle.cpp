#include <iostream>
#include <string>

int main () {
    double a, b, c;
    bool valid_1, valid_2, valid_3;
    std::string type;

    std::cout << "Enter three side lengths:" << std::endl;
    std::cin >> a >> b >> c;

    valid_1 = (a + b > c);
    valid_2 = (a + c > b);
    valid_3 = (b + c > a);

    if (valid_1 && valid_2 && valid_3) {
        if (a == b && b == c) {
            type = "equilateral";
        }
        else if (a == b || a == c || b == c) {
            type = "isoceles";
        }
        else {
            type = "scalene";
        }

        std::cout << "Your triangle is " << type << std::endl;

    }

    else {
        std::cout << "This is not a valid triangle" << std::endl;
    }


}