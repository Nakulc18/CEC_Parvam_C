#include <iostream>
using namespace std;

class Rectangle {
private:
    double length;
    double width;

public:
    // Default constructor
    Rectangle() {
        length = 0;
        width = 0;
        cout << "Default constructor" << endl;
    }

    // One-parameter constructor (Square)
    Rectangle(double side) {
        length = side;
        width = side;
        cout << "Square constructor" << endl;
    }

    // Two-parameter constructor
    Rectangle(double l, double w) {
        length = l;
        width = w;
        cout << "Two-parameter constructor" << endl;
    }

    // Copy constructor
    Rectangle(const Rectangle& r) {
        length = r.length;
        width = r.width;
        cout << "Copy constructor" << endl;
    }

    // Area function
    double area() {
        return length * width;
    }
};

int main() {
    Rectangle r1;
    Rectangle r2(5);
    Rectangle r3(4, 6);
    Rectangle r4 = r3; // Calls copy constructor

    cout << "\nArea: "
         << r1.area() << ", "
         << r2.area() << ", "
         << r3.area() << ", "
         << r4.area() << endl;

    return 0;
}