#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Account {
	string userName;
	string userPass;
	int balance;
	int pocketMoney;
};

vector<Account> accounts;
vector<string> actions = { "Deposit", "Withdraw", "Transfer", "View", "ViewOthers", "Help"};

void deposit(int& money, int& balance, int amount) {
	money -= amount;
	balance += amount;
	cout << "Succesfully deposited " << amount << " bucks.\n";
}

void withdraw(int& money, int& balance, int amount) {
	money += amount;
	balance -= amount;
	cout << "Succesfully withdrawn " << amount << " bucks.\n";
}

void transfer(int& source, int& dest, int amount, const string& destUser) {
	source -= amount;
	dest += amount;
	cout << "Succesfully transfered " << amount << " bucks to " << destUser << ".\n";
}

void viewAccount(Account& account) {
	cout << "Username: " << account.userName << "\nBalance: " << account.balance << "\nPocket Cash: " << account.pocketMoney << endl;
}

void viewOthers() {
	for (Account& acc : accounts) {
		cout << "Username: " << acc.userName << "\nBalance: " << acc.balance << endl;
	}
}

void displayActions() {
	cout << "Available actions: ";
	for (const string& action : actions) {
		cout << action << ((action == actions.back()) ? ".\n" : ", ");
	}
}

bool confirmAction(const string& input) {
	for (const string& action : actions) {
		if (action == input) return 1;
	}
	return 0;
}

bool confirmAccount(const string& user) {
	for (Account& account : accounts) {
		if (user == account.userName) return 1;
	}
	return 0;
}

int getAmount(const string& action, int& balance) {
	int amount;
	cout << "Enter the amount of money you'd like to " << action << ": ";
	cin >> amount;
	if (amount > balance) {
		cout << "Error: The amount of attempted " << action << " exceeds the current source balance.\n";
		return 0;
	}
	else if (amount <= 0) {
		cout << "Error: The amount of attempted " << action << " can't reach below 0.\n";
		return 0;
	}
	else {
		return amount;
	}
}

Account& getDestination() {
	string dest;
	cout << "Enter the transfer destination: ";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getline(cin, dest);
	if (confirmAccount(dest)) {
		for (Account& account : accounts) {
			if (dest == account.userName) return account;
		}
	}
	else {
		cout << "Error: The destination doesn't exist. Try again.\n";
	}
}

void executeAction(const string& action, Account& account) {
	int amount;
	if (action == "Deposit") {
		amount = getAmount(action, account.pocketMoney);
		deposit(account.pocketMoney, account.balance, amount);
	}
	else if (action == "Withdraw") {
		amount = getAmount(action, account.balance);
		withdraw(account.pocketMoney, account.balance, amount);
	}
	else if (action == "Transfer") {
		amount = getAmount(action, account.balance);
		Account& dest = getDestination();
		transfer(account.balance, dest.balance, amount, dest.userName);
	}
	else if (action == "View") {
		viewAccount(account);
	}
	else if (action == "ViewOthers") {
		viewOthers();
	}
	else if (action == "Help") {
		displayActions();
	}
	else {
		cout << "Error: Invalid action.\n";
	}
}

void promptAction(Account& account) {
	string action;
	cout << "Write an action: ";
	cin >> action;
	if (confirmAction(action)) {
		executeAction(action, account);
	}
	else {
		cout << action << " is not a valid action. Try again.\n";
	}
}

Account& signIn() {
	while (true) {
		string user;
		string pass;
		cout << "Enter your username: ";
		getline(cin, user);
		cout << "Enter your password: ";
		getline(cin, pass);
		for (Account& acc : accounts) {
			if (acc.userName == user && acc.userPass == pass) {
				cout << "Succesfully logged in as " << acc.userName << ".\n";
				return acc;
			}
		}
		cout << "Error: One of the credentials are incorrect. Try again.\n";
	}
}

void debuggingAccs() {
	Account a("John Doe", "123", 150, 50);
	Account b("Jake Coal", "abc123", 0, 50);
	Account c("Incredibly Richguy", "m0n0p0ly", 10000, 0);
	Account d("Incredibly Poorguy", "p3nnypl3as3", 0, 1);
	accounts.push_back(a);
	accounts.push_back(b);
	accounts.push_back(c);
	accounts.push_back(d);
}

int main() {
	cout << "--- Welcome to the ATM ---\n";
	debuggingAccs();
	Account& userAccount = signIn();
	displayActions();
	while (true) {
		promptAction(userAccount);
	}
	return 0;
}