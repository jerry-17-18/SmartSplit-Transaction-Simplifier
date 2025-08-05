#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <iomanip>  // for setw
using namespace std;

// ANSI escape codes for colored output
#define GREEN   "\033[1;32m"
#define RED     "\033[1;31m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define RESET   "\033[0m"

int main() {
	unordered_map<string, vector<pair<string, int>>> graph;
	unordered_map<string, int> netCreditDebit;

	cout << BLUE << "\n💸 Welcome to SmartSplit – Group Expense Simplifier 💸\n" << RESET;
	cout << "Enter transactions in the format: " << YELLOW << "[giver] [receiver] [amount]" << RESET << endl;
	cout << "Type " << RED << "'stop'" << RESET << " to finish input.\n\n";

	string from, to;
	int amount;
	cout << YELLOW << ">> ";
	cin >> from;

	while (from != "stop") {
		cin >> to >> amount;
		graph[from].push_back(make_pair(to, amount));
		netCreditDebit[from] -= amount;
		netCreditDebit[to] += amount;

		cout << YELLOW << ">> ";
		cin >> from;
	}

	cout << GREEN << "\n✅ Transactions recorded successfully!\n" << RESET;
	cout << "\n📊 Calculating optimal settlements...\n\n";

	priority_queue<pair<int, string>> pay;
	priority_queue<pair<int, string>> receive;

	for (auto pa : netCreditDebit) {
		if (pa.second < 0) {
			receive.push(make_pair(-pa.second, pa.first));
		} else if (pa.second > 0) {
			pay.push(make_pair(pa.second, pa.first));
		}
	}

	int txnCount = 0;
	cout << BLUE << "💼 Suggested Settlements:\n" << RESET;
	cout << left << setw(15) << "From" << setw(15) << "To" << setw(10) << "Amount\n";
	cout << "------------------------------------------\n";

	while (!receive.empty() && !pay.empty()) {
		auto p = pay.top(); pay.pop();
		auto r = receive.top(); receive.pop();

		int payamount = p.first;
		int receiveamount = r.first;
		int transactamount = min(payamount, receiveamount);

		if (payamount > receiveamount) {
			pay.push({payamount - transactamount, p.second});
		} else if (receiveamount > payamount) {
			receive.push({receiveamount - transactamount, r.second});
		}

		cout << left << setw(15) << p.second << setw(15) << r.second << "₹" << transactamount << endl;
		txnCount++;
	}

	cout << GREEN << "\n🎉 All debts settled in " << txnCount << " transactions.\n" << RESET;
	cout << "Thank you for using SmartSplit!\n\n";

	return 0;
}
