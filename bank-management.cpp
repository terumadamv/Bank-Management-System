#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void displayAccount() {
        cout << "\nAccount Number : " << accNo;
        cout << "\nName           : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    int getAccNo() {
        return accNo;
    }

    void deposit(float amt) {
        balance += amt;
        cout << "Amount Deposited Successfully!\n";
    }

    void withdraw(float amt) {
        if (amt > balance)
            cout << "Insufficient Balance!\n";
        else {
            balance -= amt;
            cout << "Withdrawal Successful!\n";
        }
    }
};

void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    outFile.write((char*)&acc, sizeof(acc));

    outFile.close();

    cout << "Account Created Successfully!\n";
}

void displayAll() {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);

    while (inFile.read((char*)&acc, sizeof(acc))) {
        acc.displayAccount();
    }

    inFile.close();
}

void depositWithdraw(int n, int option) {
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    bool found = false;

    while (file.read((char*)&acc, sizeof(acc)) && !found) {
        if (acc.getAccNo() == n) {
            acc.displayAccount();

            float amt;
            cout << "\nEnter Amount: ";
            cin >> amt;

            if (option == 1)
                acc.deposit(amt);
            else
                acc.withdraw(amt);

            int pos = (-1) * sizeof(acc);
            file.seekp(pos, ios::cur);

            file.write((char*)&acc, sizeof(acc));

            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "Account Not Found!\n";
}

int main() {
    int choice, accNo;

    do {
        cout << "\n====== BANK MANAGEMENT SYSTEM ======\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Deposit Amount\n";
        cout << "4. Withdraw Amount\n";
        cout << "5. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;

        case 2:
            displayAll();
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 1);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 2);
            break;

        case 5:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
