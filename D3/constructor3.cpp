#include<iostream>
#include<cstring>
using namespace std;
class Person {
    private :
        char* name;
        int age;
    public:
        Person() {
            name = new char[1];
            name[0] = '\0';
            age = 0;
        }    
        Person (const char* n, int a) {
            name = new char[strlen(n)+1];
            strcpy(name, n);
            age = a;
            cout << "Parameterized constructor: " << name << endl;
        }
        Person (const Person& p) {
            name = new char[strlen(p.name)+1];
            strcpy(name, p.name);
            age = p.age;
            cout << "Copy constructor: " << name << endl;
        }
        ~Person() {
            cout << "Destructor: " << name << endl;
            delete[] name;
        }
        void display() {
            cout << name << " (" << age << " years old)" << endl;
        }
    };
    int main () {
        Person p1;
        Person p2("Tom", 30);
        Person p3 = p2; 
        cout << "\nDisplaying Persons:" << endl;
        p1.display();
        p2.display();
        p3.display();
        cout << "\nEnd of main function." << endl;
        return 0;
    }