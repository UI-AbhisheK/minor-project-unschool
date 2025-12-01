#include <iostream>
using namespace std;

int main() {
    int choice;
    int cont = 1;           // 1 = continue, 2 = exit
    double balance = 10000;  // initial balance

    while (cont == 1) {
        cout << "Enter any option to be served!\n";
        cout << "1. Balance Enquiry\n";
        cout << "2. Cash Withdraw\n";
        cout << "3. Deposit Cash\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Your bank balance is: " << balance << " rs" << endl;
                break;

            case 2: {
                double amount;
                cout << "Please enter amount to withdraw: ";
                cin >> amount;
                if (amount > balance || amount <= 0) {
                    cout << "Insufficient balance or invalid amount.\n";
                } else {
                    balance -= amount;
                    cout << "Please collect your cash\n";
                    cout << "Your available balance is " << balance << " rs" << endl;
                }
                break;
            }

            case 3: {
                double amount;
                cout << "Please enter amount to deposit: ";
                cin >> amount;
                if (amount <= 0) {
                    cout << "Invalid amount.\n";
                } else {
                    balance += amount;
                    cout << "Thank you for depositing, your new balance is: "
                         << balance << " rs" << endl;
                }
                break;
            }

            case 4:
                cout << "Thank you for banking with us, have a nice day!\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }

        cout << "Do you want to perform another transaction?\n";
        cout << "Press 1 to proceed and 2 to exit\n";
        cout << "Enter your choice: ";
        cin >> cont;
    }

    cout << "Thank you for banking with us, have a nice day!\n";
    return 0;
}
