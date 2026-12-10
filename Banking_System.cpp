
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Transaction
{
public:
    string type;
    double amount;

    Transaction(string t, double a)
    {
        type = t;
        amount = a;
    }

    void display()
    {
        cout << type << " : Rs. "
             << fixed << setprecision(2)
             << amount << endl;
    }
};

class Account
{
public:
    int accountNumber;
    double balance;
    vector<Transaction> history;

    Account(int number, double initialBalance)
    {
        accountNumber = number;
        balance = initialBalance;
    }

    void deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            history.push_back(Transaction("Deposit", amount));
            cout << "Deposit successful!" << endl;
        }
        else
            cout << "Invalid amount!" << endl;
    }

    void withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance -= amount;
            history.push_back(Transaction("Withdrawal", amount));
            cout << "Withdrawal successful!" << endl;
        }
        else
            cout << "Insufficient balance or invalid amount!" << endl;
    }

    void transfer(Account &receiver, double amount)
    {
        if (&receiver == this)
        {
            cout << "Cannot transfer to same account!" << endl;
        }
        else if (amount > 0 && amount <= balance)
        {
            balance -= amount;
            receiver.balance += amount;

            history.push_back(Transaction("Transfer Sent", amount));
            receiver.history.push_back(Transaction("Transfer Received", amount));

            cout << "Transfer successful!" << endl;
        }
        else
            cout << "Invalid amount or insufficient balance!" << endl;
    }

    void showBalance()
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Current Balance: Rs. "
             << fixed << setprecision(2) << balance << endl;
    }

    void showHistory()
    {
        cout << "\nTransaction History:\n";

        if (history.empty())
            cout << "No transactions yet.\n";

        for (int i = 0; i < history.size(); i++)
            history[i].display();
    }
};

class Customer
{
public:
    string name;
    Account account;

    Customer(string n, int number, double amount)
        : name(n), account(number, amount)
    {
    }
};

int main()
{
    string name1, name2;
    int number1, number2;
    double balance1, balance2;

    cout << "===== BANKING SYSTEM =====\n";

    cout << "Enter first customer name: ";
    cin >> name1;
    cout << "Enter account number: ";
    cin >> number1;
    cout << "Enter initial balance: ";
    cin >> balance1;

    cout << "\nEnter second customer name: ";
    cin >> name2;
    cout << "Enter account number: ";
    cin >> number2;
    cout << "Enter initial balance: ";
    cin >> balance2;

    if (number1 == number2 || balance1 < 0 || balance2 < 0)
    {
        cout << "Invalid account details!" << endl;
        return 0;
    }

    Customer c1(name1, number1, balance1);
    Customer c2(name2, number2, balance2);

    int choice;
    double amount;

    do
    {
        cout << "\n===== BANK MENU =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Transaction History\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 5)
        {
            int accountChoice;
            cout << "Select Account (1 or 2): ";
            cin >> accountChoice;

            if (accountChoice != 1 && accountChoice != 2)
            {
                cout << "Invalid account!" << endl;
                continue;
            }

            Account &selected =
                (accountChoice == 1) ? c1.account : c2.account;

            switch (choice)
            {
                case 1:
                    cout << "Enter deposit amount: ";
                    cin >> amount;
                    selected.deposit(amount);
                    break;

                case 2:
                    cout << "Enter withdrawal amount: ";
                    cin >> amount;
                    selected.withdraw(amount);
                    break;

                case 3:
                    cout << "Enter transfer amount: ";
                    cin >> amount;

                    if (accountChoice == 1)
                        selected.transfer(c2.account, amount);
                    else
                        selected.transfer(c1.account, amount);
                    break;

                case 4:
                    selected.showBalance();
                    break;

                case 5:
                    selected.showHistory();
                    break;
            }
        }
        else if (choice == 6)
            cout << "Thank you for using our bank!" << endl;
        else
            cout << "Invalid choice!" << endl;

    } while (choice != 6);

    return 0;
}

