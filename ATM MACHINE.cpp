#include <iostream>
#include <string>
using namespace std;

// Base class for the ATM machine
class ATM {
    public:
    	int balance;
        ATM(int initial_balance = 0) {
            balance = initial_balance;
        }
        virtual void display_menu() {
            cout << "ATM Menu:" << endl;
            cout << "1. Check Balance" << endl;
            cout << "2. Deposit" << endl;
            cout << "3. Withdraw" << endl;
            cout << "4. Exit" << endl;
        }
};

// Derived class for the Deposit function
class Deposit : public ATM {
    public:
        Deposit(int initial_balance = 0) : ATM(initial_balance) {}
        void deposit_amount(int amount) {
            balance += amount;
            cout << "Deposit successful. New balance: " << balance << endl;
        }
};

// Derived class for the Withdraw function
class Withdraw : public ATM {
    public:
        Withdraw(int initial_balance = 0) : ATM(initial_balance) {}
        void withdraw_amount(int amount) {
            if (amount > balance) {
                cout << "Insufficient balance." << endl;
            }
            else {
                balance -= amount;
                cout << "Withdrawal successful. New balance: " << balance << endl;
            }
        }
};

// Derived class for the PIN verification
class PINVerification : public ATM {
    private:
        string pin;
    public:
        PINVerification(int initial_balance = 0, string pin_number = "1234") : ATM(initial_balance) {
            pin = pin_number;
        }
        bool verify_pin(string pin_number) {
            if (pin_number == pin) {
                return true;
            }
            else {
                return false;
            }
        }
};

// Main function to test the ATM machine
int main() {
    int initial_balance = 5000;
    int choice, amount;
    string pin_number;
    ATM *atm;
    Deposit deposit(initial_balance);
    Withdraw withdraw(initial_balance);
    PINVerification pin(initial_balance);
    
    cout << "Welcome to the ATM machine." << endl;
    
    // Loop until correct PIN is entered
    do {
        cout << "Please enter your PIN: ";
        cin >> pin_number;
        if (!pin.verify_pin(pin_number)) {
            cout << "Invalid PIN. Please try again." << endl;
        }
    } while (!pin.verify_pin(pin_number));
    
    atm = &deposit; // Use deposit function by default
    
    // Loop until user chooses to exit
    while (true) {
        atm->display_menu();
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: 
                cout << "Current balance: " << deposit.balance << endl; 
                break;
            case 2:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                deposit.deposit_amount(amount);
                break;
            case 3:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                withdraw.withdraw_amount(amount);
                break;
            case 4:
                cout << "Exiting ATM..." << endl;
                return 0;
            default: 
                cout << "Invalid choice." << endl;
                break;
        }
    }
}

