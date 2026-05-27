#include<iostream>
using namespace std;
class resource {
    private:
        int *data;
        int id;
    public:
        resource(int id, int value) {
            this->id = id;
            data = new int(value);
            cout << "Resource " << id << " acquired with value " << value << endl;
        }
        // Copy constructor
        resource(const resource &r) {           
            id = r.id;
            data = new int(*r.data); // Deep copy
            cout << "Resource " << id << " copied with value " << *data << endl;
        }   
        ~resource() {
            cout << "Resource " << id << " released with value " << *data << endl;
            delete data;
        }
        void display() {
            cout << "Resource " << id << " has value " << *data << endl;
        }
};
int main() {    
    resource r1(1, 100);
    r1.display();

    resource r2 = r1; // Copy constructor called
    r2.display();

    return 0;
}