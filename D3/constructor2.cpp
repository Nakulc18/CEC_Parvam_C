#include <iostream>
#include<cstring>
using namespace std;
class Student {
    public:
        char* name;
        int age;
        Student(const char* n, int a) {
            age=a;
            name = new char[strlen(n)+1];
            strcpy(name, n);
        }
     Student (const Student& s) {
        age = s.age;
        name = new char[strlen(s.name)+1];
        strcpy(name, s.name);
        cout << "Copy constructor called! " << endl;
     }
     void display(){
        cout << "name: " << "("<< age << ")" << endl;
     }
     ~Student() {
        delete[] name;
     }
};
int main(){
    Student s1("Riya", 20);
    s1.display();

    Student s2 = s1; // This will call the copy constructor
    s2.display();

    return 0;
}