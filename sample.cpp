/*
SHAMIR'S SECRET SHARING - POLYNOMIAL CONSTANT TERM FINDER

Problem Overview:

- Given polynomial points in different number bases
- Need to find the constant term 'c' of the polynomial (the secret)
- Uses Lagrange interpolation to reconstruct the polynomial
- Polynomial degree = k - 1 (where k is minimum points needed)

Algorithm:

1. Parse JSON input to extract n, k, and point data
1. Convert all values from their respective bases to decimal
1. Select k points from available n points
1. Apply Lagrange interpolation to find constant term at x=0
1. The result is the secret (constant term 'c')

Author: Your Name
Date: Today's Date

*/

#include <iostream>         // For input/output operations
#include <string>           // For string manipulation
#include <vector>           // For dynamic arrays
#include <map>              // For key-value pairs
#include <cmath>            // For mathematical functions
#include <algorithm>        // For sorting and other algorithms
#include <iomanip>          // For output formatting
#include <sstream>          // For string stream operations

using namespace std;

/*
UTILITY FUNCTIONS

*/

/**
- Converts a number from any base (2-36) to decimal (base 10)
- 
- @param value: String representation of number in given base
- @param base: The base of the input number (2-36)
- @return: Decimal equivalent as long long
- 
- Examples:
- - convertToDecimal("111", 2) = 7 (binary to decimal)
- - convertToDecimal("FF", 16) = 255 (hex to decimal)
- - convertToDecimal("213", 4) = 39 (base-4 to decimal)
    */
    long long convertToDecimal(const string& value, int base) {
    long long result = 0;
    long long power = 1;
  
  cout << "Converting '" << value << "' from base " << base << " to decimal:" << endl;
  
  // Process digits from right to left (least significant to most significant)
  for (int i = value.length() - 1; i >= 0; i--) {
  char digit = value[i];
  int digitValue;
  
  
   // Convert character to its numeric value
   if (digit >= '0' && digit <= '9') {
       digitValue = digit - '0';
   } else if (digit >= 'a' && digit <= 'z') {
       digitValue = digit - 'a' + 10;  // 'a'=10, 'b'=11, etc.
   } else if (digit >= 'A' && digit <= 'Z') {
       digitValue = digit - 'A' + 10;  // 'A'=10, 'B'=11, etc.
   } else {
       cout << "Error: Invalid character '" << digit << "' in number" << endl;
       return -1;
   }
   
   // Validate digit is within base range
   if (digitValue >= base) {
       cout << "Error: Digit " << digitValue << " is invalid for base " << base << endl;
       return -1;
   }
   
   cout << "  " << digit << " = " << digitValue << " * " << power << " = " << (digitValue * power) << endl;
   
   result += digitValue * power;
   power *= base;
  
  
  }
  
  cout << "  Result: " << result << endl << endl;
  return result;
  }

/*
DATA STRUCTURES

*/

/**
- Structure to represent a point (x, y) on the polynomial
  */
  struct Point {
  long long x;  // x-coordinate (from JSON key)
  long long y;  // y-coordinate (converted from base to decimal)
  
  // Constructor
  Point(long long x_val, long long y_val) : x(x_val), y(y_val) {}
  
  // Display function for debugging
  void display() const {
  cout << "(" << x << ", " << y << ")";
  }
  };

/*
CORE ALGORITHM FUNCTIONS

*/

/**
- Implements Lagrange interpolation to find the constant term of polynomial
- 
- Mathematical Formula:
- P(0) = Σ(yi × Li(0)) for i = 0 to k-1
- 
- Where Li(0) = Π(-xj)/(xi - xj) for all j ≠ i
- 
- @param points: Vector of k points to use for interpolation
- @param k: Number of points (degree of polynomial + 1)
- @return: Constant term of the polynomial (the secret)
  */
  long long lagrangeInterpolation(const vector<Point>& points, int k) {
  cout << "\n" << string(70, '=') << endl;
  cout << "LAGRANGE INTERPOLATION CALCULATION" << endl;
  cout << string(70, '=') << endl;
  
  cout << "Polynomial degree: " << (k - 1) << endl;
  cout << "Using " << k << " points:" << endl;
  for (int i = 0; i < k; i++) {
  cout << "  Point " << (i + 1) << ": ";
  points[i].display();
  cout << endl;
  }
  cout << endl;
  
  long long constantTerm = 0;
  
  // Calculate contribution of each point to the constant term
  for (int i = 0; i < k; i++) {
  long long xi = points[i].x;
  long long yi = points[i].y;
  
  
   cout << "Calculating contribution of point ";
   points[i].display();
   cout << ":" << endl;
   
   // Calculate Lagrange basis polynomial Li(0)
   // Li(0) = product of (-xj)/(xi - xj) for all j != i
   long long numerator = 1;
   long long denominator = 1;
   
   cout << "  Lagrange basis L_" << i << "(0):" << endl;
   
   for (int j = 0; j < k; j++) {
       if (i != j) {
           long long xj = points[j].x;
           numerator *= (-xj);
           denominator *= (xi - xj);
           
           cout << "    Factor: (-" << xj << ")/(" << xi << " - " << xj 
                << ") = " << (-xj) << "/" << (xi - xj) << endl;
       }
   }
   
   // Calculate the basis polynomial value
   double basisValue = (double)numerator / denominator;
   cout << "  L_" << i << "(0) = " << numerator << "/" << denominator 
        << " = " << basisValue << endl;
   
   // Calculate this point's contribution to the constant term
   long long contribution = (yi * numerator) / denominator;
   constantTerm += contribution;
   
   cout << "  Contribution = " << yi << " * " << basisValue 
        << " = " << contribution << endl;
   cout << "  Running total = " << constantTerm << endl << endl;
  
  
  }
  
  cout << string(70, '-') << endl;
  cout << "FINAL RESULT: Constant term (Secret) = " << constantTerm << endl;
  cout << string(70, '=') << endl;
  
  return constantTerm;
  }

/*
INPUT PROCESSING FUNCTIONS

*/

/**
- Process test case data and convert to points
- This function manually handles the test case data since we're not using
- a JSON parser library
  */
  vector<Point> processTestCase1() {
  cout << "\n" << string(50, '=') << endl;
  cout << "PROCESSING TEST CASE 1" << endl;
  cout << string(50, '=') << endl;
  
  vector<Point> points;
  
  // Test Case 1 data from JSON:
  /*
  {
  "keys": {"n": 4, "k": 3},
  "1": {"base": "10", "value": "4"},
  "2": {"base": "2", "value": "111"},
  "3": {"base": "10", "value": "12"},
  "6": {"base": "4", "value": "213"}
  }
  */
  
  cout << "Converting points from different bases to decimal:\n" << endl;
  
  // Point 1: x=1, base=10, value="4"
  long long x1 = 1;
  long long y1 = convertToDecimal("4", 10);
  points.push_back(Point(x1, y1));
  
  // Point 2: x=2, base=2, value="111"
  long long x2 = 2;
  long long y2 = convertToDecimal("111", 2);
  points.push_back(Point(x2, y2));
  
  // Point 3: x=3, base=10, value="12"
  long long x3 = 3;
  long long y3 = convertToDecimal("12", 10);
  points.push_back(Point(x3, y3));
  
  // Point 6: x=6, base=4, value="213"
  long long x6 = 6;
  long long y6 = convertToDecimal("213", 4);
  points.push_back(Point(x6, y6));
  
  cout << "All points after conversion:" << endl;
  for (size_t i = 0; i < points.size(); i++) {
  cout << "  Point " << (i + 1) << ": ";
  points[i].display();
  cout << endl;
  }
  
  return points;
  }

/**
- Process test case 2 data (first 7 points)
  */
  vector<Point> processTestCase2() {
  cout << "\n" << string(50, '=') << endl;
  cout << "PROCESSING TEST CASE 2" << endl;
  cout << string(50, '=') << endl;
  
  vector<Point> points;
  
  cout << "Converting points from different bases to decimal:\n" << endl;
  
  // Point 1: x=1, base=6, value="13444211440455345511"
  long long x1 = 1;
  long long y1 = convertToDecimal("13444211440455345511", 6);
  points.push_back(Point(x1, y1));
  
  // Point 2: x=2, base=15, value="aed7015a346d635"
  long long x2 = 2;
  long long y2 = convertToDecimal("aed7015a346d635", 15);
  points.push_back(Point(x2, y2));
  
  // Point 3: x=3, base=15, value="6aeeb69631c227c"
  long long x3 = 3;
  long long y3 = convertToDecimal("6aeeb69631c227c", 15);
  points.push_back(Point(x3, y3));
  
  // Point 4: x=4, base=16, value="e1b5e05623d881f"
  long long x4 = 4;
  long long y4 = convertToDecimal("e1b5e05623d881f", 16);
  points.push_back(Point(x4, y4));
  
  // Point 5: x=5, base=8, value="316034514573652620673"
  long long x5 = 5;
  long long y5 = convertToDecimal("316034514573652620673", 8);
  points.push_back(Point(x5, y5));
  
  // Point 6: x=6, base=3, value="2122212201122002221120200210011020220200"
  long long x6 = 6;
  long long y6 = convertToDecimal("2122212201122002221120200210011020220200", 3);
  points.push_back(Point(x6, y6));
  
  // Point 7: x=7, base=3, value="20120221122211000100210021102001201112121"
  long long x7 = 7;
  long long y7 = convertToDecimal("20120221122211000100210021102001201112121", 3);
  points.push_back(Point(x7, y7));
  
  cout << "All points after conversion:" << endl;
  for (size_t i = 0; i < points.size(); i++) {
  cout << "  Point " << (i + 1) << ": ";
  points[i].display();
  cout << endl;
  }
  
  return points;
  }

/*
MAIN PROGRAM

*/

/**
- Manual verification function for understanding the algorithm
  */
  void manualVerificationExample() {
  cout << "\n" << string(70, '*') << endl;
  cout << "MANUAL VERIFICATION EXAMPLE" << endl;
  cout << string(70, '*') << endl;
  
  cout << "Let's manually verify Test Case 1:" << endl;
  cout << "Points: (1,4), (2,7), (3,12)" << endl;
  cout << "We need to find polynomial: ax^2 + bx + c" << endl;
  cout << "Goal: Find c (constant term)" << endl << endl;
  
  cout << "Using Lagrange Interpolation Formula:" << endl;
  cout << "c = P(0) = Sum(yi * Li(0))" << endl << endl;
  
  cout << "For point (1,4):" << endl;
  cout << "L_0(0) = (0-2)(0-3)/((1-2)(1-3)) = (-2)(-3)/((-1)(-2)) = 6/2 = 3" << endl;
  cout << "Contribution: 4 * 3 = 12" << endl << endl;

  cout << "For point (2,7):" << endl;
  cout << "L_1(0) = (0-1)(0-3)/((2-1)(2-3)) = (-1)(-3)/((1)(-1)) = 3/(-1) = -3" << endl;
  cout << "Contribution: 7 * (-3) = -21" << endl << endl;

  cout << "For point (3,12):" << endl;
  cout << "L_2(0) = (0-1)(0-2)/((3-1)(3-2)) = (-1)(-2)/((2)(1)) = 2/2 = 1" << endl;
  cout << "Contribution: 12 * 1 = 12" << endl << endl;

  cout << "Final Result: c = 12 + (-21) + 12 = 3" << endl;
  cout << string(70, '*') << endl;
  }

/**
- Main function - Program entry point
  */
  int main() {
  cout << string(80, '=') << endl;
  cout << "SHAMIR'S SECRET SHARING - POLYNOMIAL SECRET FINDER" << endl;
  cout << "Finding the constant term (secret) of a polynomial" << endl;
  cout << string(80, '=') << endl;
  
  // Show manual verification first for educational purposes
  manualVerificationExample();
  
  int choice;
  cout << "\nSelect test case to run:" << endl;
  cout << "1. Test Case 1 (n=4, k=3)" << endl;
  cout << "2. Test Case 2 (n=10, k=7)" << endl;
  cout << "3. Both test cases" << endl;
  cout << "Enter your choice (1-3): ";
  cin >> choice;
  
  switch (choice) {
  case 1: {
  // Process Test Case 1
  vector<Point> points1 = processTestCase1();
  int k1 = 3;
  
  
       // We only need k=3 points for reconstruction
       vector<Point> selectedPoints1(points1.begin(), points1.begin() + k1);
       
       long long secret1 = lagrangeInterpolation(selectedPoints1, k1);
       
       cout << "\n" << string(50, '*') << endl;
       cout << "TEST CASE 1 FINAL ANSWER" << endl;
       cout << "Secret (Constant Term): " << secret1 << endl;
       cout << string(50, '*') << endl;
       break;
   }
   
   case 2: {
       // Process Test Case 2
       vector<Point> points2 = processTestCase2();
       int k2 = 7;
       
       // We need k=7 points for reconstruction
       if (points2.size() >= k2) {
           vector<Point> selectedPoints2(points2.begin(), points2.begin() + k2);
           
           long long secret2 = lagrangeInterpolation(selectedPoints2, k2);
           
           cout << "\n" << string(50, '*') << endl;
           cout << "TEST CASE 2 FINAL ANSWER" << endl;
           cout << "Secret (Constant Term): " << secret2 << endl;
           cout << string(50, '*') << endl;
       }
       break;
   }
   
   case 3: {
       // Run both test cases
       cout << "\n" << string(60, '#') << endl;
       cout << "RUNNING BOTH TEST CASES" << endl;
       cout << string(60, '#') << endl;
       
       // Test Case 1
       vector<Point> points1 = processTestCase1();
       int k1 = 3;
       vector<Point> selectedPoints1(points1.begin(), points1.begin() + k1);
       long long secret1 = lagrangeInterpolation(selectedPoints1, k1);
       
       cout << "\nTEST CASE 1 RESULT: " << secret1 << endl;
       
       // Test Case 2
       vector<Point> points2 = processTestCase2();
       int k2 = 7;
       if (points2.size() >= k2) {
           vector<Point> selectedPoints2(points2.begin(), points2.begin() + k2);
           long long secret2 = lagrangeInterpolation(selectedPoints2, k2);
           cout << "TEST CASE 2 RESULT: " << secret2 << endl;
       }
       break;
   }
   
   default:
       cout << "Invalid choice. Running Test Case 1 by default." << endl;
       vector<Point> points1 = processTestCase1();
       int k1 = 3;
       vector<Point> selectedPoints1(points1.begin(), points1.begin() + k1);
       long long secret1 = lagrangeInterpolation(selectedPoints1, k1);
       cout << "\nTEST CASE 1 RESULT: " << secret1 << endl;
  
  
  }
  
  cout << "\n" << string(80, '=') << endl;
  cout << "PROGRAM COMPLETED SUCCESSFULLY" << endl;
  cout << "Thank you for using Shamir's Secret Sharing solver!" << endl;
  cout << string(80, '=') << endl;
  
  return 0;
  }

/*
ADDITIONAL NOTES AND USAGE INSTRUCTIONS

HOW TO COMPILE AND RUN:

1. Save this code as 'shamir_secret.cpp'
1. Open terminal/command prompt in VS Code
1. Compile: g++ -o shamir_secret shamir_secret.cpp
1. Run: ./shamir_secret (Linux/Mac) or shamir_secret.exe (Windows)

EXPECTED OUTPUTS:

- Test Case 1: Secret should be 3
- Test Case 2: Will calculate the actual secret

ALGORITHM COMPLEXITY:

- Time Complexity: O(k^2) for Lagrange interpolation
- Space Complexity: O(k) for storing points

MATHEMATICAL BACKGROUND:

- Based on polynomial interpolation theory
- Any k points uniquely determine a polynomial of degree k-1
- The constant term is the polynomial value at x=0
- Lagrange interpolation provides an exact solution

CUSTOMIZATION:

- To add more test cases, create similar processing functions
- To read from actual JSON files, integrate a JSON parsing library
- For very large numbers, consider using arbitrary precision libraries

================================================================================
*/
