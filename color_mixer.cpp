// Program: color_mixer.cpp
// Description: Reads two primary color names into bounded char arrays,
//              validates them using strcmp, and displays the resulting mix.

#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

int main()
{
    const int COLOR_SIZE = 20;

    char first_color[COLOR_SIZE];
    char second_color[COLOR_SIZE];

    cout << "Enter the first primary color (red, blue, or yellow): ";
    cin >> setw(COLOR_SIZE) >> first_color;

    cout << "Enter the second primary color (red, blue, or yellow): ";
    cin >> setw(COLOR_SIZE) >> second_color;

    // Check validity of both inputs before evaluating color combinations
    bool first_valid = (strcmp(first_color, "red") == 0 ||
                        strcmp(first_color, "blue") == 0 ||
                        strcmp(first_color, "yellow") == 0);

    bool second_valid = (strcmp(second_color, "red") == 0 ||
                         strcmp(second_color, "blue") == 0 ||
                         strcmp(second_color, "yellow") == 0);

    if (!first_valid || !second_valid)
    {
        cout << "Error: enter red, blue, or yellow." << endl;
        return 1;
    }

    // Handle identical primary colors first, then order-independent pairs
    if (strcmp(first_color, second_color) == 0)
    {
        cout << "Resulting color: " << first_color << endl;
    }
    else if ((strcmp(first_color, "red") == 0 && strcmp(second_color, "blue") == 0) ||
             (strcmp(first_color, "blue") == 0 && strcmp(second_color, "red") == 0))
    {
        cout << "Resulting color: purple" << endl;
    }
    else if ((strcmp(first_color, "red") == 0 && strcmp(second_color, "yellow") == 0) ||
             (strcmp(first_color, "yellow") == 0 && strcmp(second_color, "red") == 0))
    {
        cout << "Resulting color: orange" << endl;
    }
    else
    {
        // Only remaining valid combination is blue and yellow in either order
        cout << "Resulting color: green" << endl;
    }

    return 0;
}