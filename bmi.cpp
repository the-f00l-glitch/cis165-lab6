// Program: bmi.cpp
// Description: Calculates Body Mass Index (BMI) from weight in pounds and
//              height in inches, validates positive inputs, and classifies
//              the result.

#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    const double BMI_CONVERSION_FACTOR = 703.0;
    const double UNDERWEIGHT_LIMIT = 18.5;
    const double OPTIMAL_LIMIT = 25.0;

    double weight = 0.0;
    double height = 0.0;
    double bmi = 0.0;

    cout << "Enter weight in pounds: ";
    cin >> weight;

    cout << "Enter height in inches: ";
    cin >> height;

    // Validate that both inputs are strictly positive before dividing
    if (weight <= 0.0 || height <= 0.0)
    {
        cout << "Error: weight and height must be positive." << endl;
        return 1;
    }

    // Calculate BMI using unrounded values
    bmi = weight * BMI_CONVERSION_FACTOR / (height * height);

    cout << fixed << setprecision(2);
    cout << "BMI: " << bmi << " - ";

    // Classify using unrounded BMI so boundary endpoints are exact
    if (bmi < UNDERWEIGHT_LIMIT)
    {
        cout << "Underweight" << endl;
    }
    else if (bmi <= OPTIMAL_LIMIT)
    {
        cout << "Optimal weight" << endl;
    }
    else
    {
        cout << "Overweight" << endl;
    }

    return 0;
}