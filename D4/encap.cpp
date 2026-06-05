#include <iostream>
#include<string>

using namespace std;

class Student{
     private:
         string name;
         int age;
         double cgpa;
     
    public:
        string getName () const {return name;}
        int getAge () const {return age;}
        double getCgpa () const {return cgpa;}

        void setName (const string& n) {name =n; }
        
        void setAge ( int a ){
            if ( a > 0 && a < 150 ) {
                age = a;
            } else {
                cout << "Invalid age!" << endl;
            }
        }

        void setCgpa ( double c ){
            if ( c >= 0.0 && c <= 10.0 ) {
                cgpa = c;
            } else {
                cout << "Invalid CGPA! Must be between 0.0 and 10.0." << endl;
            }
        }
};

int main() {
    Student s1;
    s1.setName("Riya");
    s1.setAge(20);
    s1.setCgpa(8.5);

    cout << "Student Name: " << s1.getName() << endl;
    cout << "Student Age: " << s1.getAge() << endl;
    cout << "Student CGPA: " << s1.getCgpa() << endl;

    return 0;
}