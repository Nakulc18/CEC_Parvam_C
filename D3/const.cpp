#include<iostream>
using namespace std;
class student {
     public:
          string name;
          int age;

          Student(){
            name = "Unknown";
            age = 0;
            cout << "Default constructor called! " << endl;
          }
};