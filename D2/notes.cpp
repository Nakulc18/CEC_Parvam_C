#include <iostream>
using namespace std;

class BankAccount {
    private: 
        double balance;
        string accountNumber;
    protected :
        string accountHolderName;
    public:
        BankAccount(string name, string accNo) {
            accountHolderName = name;
            accountNumber = accNo;
            balance = 0.0;
        }

        void deposit(double amount){
            if (amount>0) {
                balance =+ amount;
                cout << "Deposited $ " << amount << endl;
            }
        }
        void showBalance(){
            cout << "Balance $ " << balance << endl; 
        }
};

class SavingsAccount : public BankAccount {

    public:
         SavingsAccount(string name, string accNo)
           : BankAccount( name, accNo){}

        void showHolder(){
            cout << "Account Holder : " << accountHolderName << endl;
        }
};

int main() {
    BankAccount acc("GANDU", "A1001" );
    acc.deposit(1000);
    acc.showBalance();

    SavingsAccount sav("Riya" , "S2001");
    sav.showHolder();

    return 0;
}