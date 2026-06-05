#include<iostream>
#include<string>

using namespace std;

class Employee {
    private:
        int id;
        string name; 
        double salary;
        string department;
    public:
        void setSalary(double s) {
            salary = s;
        }

        Employee (int i, string n , double s, string d){
            id = i;
            setName (n) ;
            setSalary (s) ;
            department = d;
        }    
        int getId() const {return id;}
        string getName() const {return name;}
        double getSalary() const {return salary;}
        string getDepartment() const {return department;}

        void setName (const string& n) {
            if ( n.length() >= 2 ) {
                name = n;
            }
            else {
                cout << "Invalid name! Name must be at least 2 characters long." << endl;
            }
        }

        void setDepartment (const string& d) {
            department = d;
        }
        
        void giveRaise (double percentage) {
            if (percentage > 0) {
                salary += salary * (percentage / 100);
            } else {
                cout << "Invalid raise percentage! Must be greater than 0." << endl;
            }
}
};
int main() {
    Employee emp1(18, "Riya", 50000.0, "HR");
    Employee emp2(16, "Curd", 60000.0, "IT");

    cout << "Employee ID: " << emp1.getId() << endl;
    cout << "Employee Name: " << emp1.getName() << endl;
    cout << "Employee Salary: $" << emp1.getSalary() << endl;
    cout << "Employee Department: " << emp1.getDepartment() << endl;

    cout << "\nEmployee ID: " << emp2.getId() << endl;
    cout << "Employee Name: " << emp2.getName() << endl;
    cout << "Employee Salary: $" << emp2.getSalary() << endl;
    cout << "Employee Department: " << emp2.getDepartment() << endl;

    emp1.giveRaise(10.0);
    emp2.giveRaise(5.0);

    cout << "\nAfter raise:" << endl;
    cout << "Employee ID: " << emp1.getId() << endl;
    cout << "Employee Name: " << emp1.getName() << endl;
    cout << "Employee Salary: $" << emp1.getSalary() << endl;
    cout << "Employee Department: " << emp1.getDepartment() << endl;

    cout << "\nEmployee ID: " << emp2.getId() << endl;
    cout << "Employee Name: " << emp2.getName() << endl;
    cout << "Employee Salary: $" << emp2.getSalary() << endl;
    cout << "Employee Department: " << emp2.getDepartment() << endl;

    return 0;
}
