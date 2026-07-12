// ***************************************************************** Project2  ***************************************************************************
// ************************************************************ ATM System ******************************************************************

#include <iostream>
using namespace std;
#include <string>
#include <iomanip>
#include<vector>
#include <fstream>


const string fileName = "Clients5656.txt";

struct stClientData {

	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance;

};



vector <string> funcSplitString(string s1, string separator) {

	string word = "";
	vector<string> vWord;

	for (short i = 0; i < s1.length(); i++) {
		if (s1.substr(i, separator.length()) == separator) {
			vWord.push_back(word);
			word = "";
			i += separator.length() - 1;
		}
		else {
			word += s1[i];
		}

	}

	if (word != "") {
		vWord.push_back(word);
	}
	return vWord;

}


stClientData funcConvertLineToRecord(string s1, string separator) {

	stClientData clientData;
	vector<string>vClientData;

	vClientData = funcSplitString(s1, "#//#");
	clientData.accountNumber = vClientData[0];
	clientData.pinCode = vClientData[1];
	clientData.name = vClientData[2];
	clientData.phone = vClientData[3];
	clientData.accountBalance = stod(vClientData[4]);

	return clientData;

}




vector <stClientData> funcLoadDataFromFile(string fileName) {

	vector <stClientData> vClientData;
	fstream myFile;
	myFile.open(fileName, ios::in);


	if (myFile.is_open()) {

		string line;
		stClientData client;

		while (getline(myFile, line)) {
			client = funcConvertLineToRecord(line, "#//#");
			vClientData.push_back(client);
		}
		myFile.close();
	}

	return vClientData;
}




void funcSaveDataToFile(string fileName, vector<stClientData>& vClientData) {
	ofstream outFile(fileName);

	if (outFile.is_open()) {
		for (stClientData& client : vClientData) {
			if (client.accountNumber != "") {
				outFile << client.accountNumber << "#//#"
					<< client.pinCode << "#//#"
					<< client.name << "#//#"
					<< client.phone << "#//#"
					<< client.accountBalance << endl;
			}
		}
		outFile.close();
	}

}








string funcReadAccountNumber() {

	string accountNumber = "";
	cout << "\nPlease Enter Account Number : ";
	cin >> accountNumber;
	return accountNumber;
}


string funcReadPINCode() {

	string pinCode = "";
	cout << "\nPlease Enter PIN Code : ";
	cin >> pinCode;
	return pinCode;
}


void funcQuickWithdraw(stClientData &clientData) {

	short choice;
	char sure = 'y';
	short withdrawAmonut = 0;
	vector <stClientData> vClientData = funcLoadDataFromFile(fileName);

	cout << "\n";
	cout << "[1] 20 \t\t         [2] 50\n";
	cout << "[3] 100 \t\t [4] 200\n";
	cout << "[5] 400 \t\t [6] 600\n";
	cout << "[7] 800 \t\t [8] 1000\n";
	cout << "[9] Exit\n";
	cout << "=======================================\n";

	cout << "Your Balace is : " << clientData.accountBalance;
	cout << "\nChoose What to withdraw from? [1-9] : ";
	cin >> choice;

	if (choice == 9) return;

	switch (choice) {
	case 1: withdrawAmonut = 20; break;
	case 2: withdrawAmonut = 50; break;
	case 3: withdrawAmonut = 100; break;
	case 4: withdrawAmonut = 200; break;
	case 5: withdrawAmonut = 400; break;
	case 6: withdrawAmonut = 600; break;
	case 7: withdrawAmonut = 800; break;
	case 8: withdrawAmonut = 1000; break;
	default: cout << "\nInvalid Choice.\n";
		system("pause>0");
		return;
	}

	if (withdrawAmonut > clientData.accountBalance) {
		cout << "\nAmount Exceeds your balance , Make another Choice.\n";
		cout << "Press any key to continue...";
		system("pause>0");
		return;
	}

	cout << "\n\n";
	cout << "Are You sure you want to perform this transaction?? [Y:N] : ";
	cin >> sure;

	if (sure == 'y' || sure == 'Y') {
		clientData.accountBalance -= withdrawAmonut;
	}
	else {
		return;
	}

	for (stClientData& c : vClientData) {
		if (c.accountNumber == clientData.accountNumber) {
			c.accountBalance = clientData.accountBalance;
			break;
		}
	}

	funcSaveDataToFile(fileName, vClientData);
	cout << "\n\n";
	cout << "Done Successfully , New Balance is : " << clientData.accountBalance;

}


void funcNormalWithdraw(stClientData& clientData) {


	char sure = 'y';
	vector <stClientData> vClientData = funcLoadDataFromFile(fileName);
	int withdrawAmonut = 0;

	while (true) {
		do {
			cout << "Enter an amount multiple of 5's? : ";
			cin >> withdrawAmonut;
		} while (withdrawAmonut % 5 != 0);


		if (withdrawAmonut > clientData.accountBalance) {
			cout << "\nAmount Exceeds your balance , Make another Choice.\n";
			cout << "\nPress Any Key To Continue...\n\n";
			system("pause>0");
			continue;

		}
		break;
	}

	cout << "\n\n";
	cout << "Are You sure you want to perform this transaction?? [Y:N] : ";
	cin >> sure;

	if (sure == 'y' || sure == 'Y') {
		clientData.accountBalance -= withdrawAmonut;
	}
	else {
		return;
	}

	for (stClientData& c : vClientData) {
		if (c.accountNumber == clientData.accountNumber) {
			c.accountBalance = clientData.accountBalance;
			break;
		}
	}

	funcSaveDataToFile(fileName, vClientData);
	cout << "\n\n";
	cout << "Done Successfully , New Balance is : " << clientData.accountBalance;

}



void funcDepositeScreen(stClientData& clientData) {


	char sure = 'y';
	vector <stClientData> vClientData = funcLoadDataFromFile(fileName);
	int depositeAmount = 0;

	cout << "\n\n";
	while (true) {
		do {
			cout << "Enter a positive Deposite Amoont : ";
			cin >> depositeAmount;
		} while (depositeAmount <= 0);


		cout << "\n\n";
		cout << "Are You sure you want to perform this transaction?? [Y:N] : ";
		cin >> sure;

		if (sure == 'y' || sure == 'Y') {
			clientData.accountBalance += depositeAmount;
		}
		else {
			cout << "\nPress any key to continue...";
			system("pause>0");
			continue;
		}
		break;
	}

	for (stClientData& c : vClientData) {
		if (c.accountNumber == clientData.accountNumber) {
			c.accountBalance = clientData.accountBalance;
			break;
		}
	}

	funcSaveDataToFile(fileName, vClientData);
	cout << "\n\n";
	cout << "Done Successfully , New Balance is : " << clientData.accountBalance;

}


void funcCheckBalanceScreen(stClientData clientData) {

	cout << "\nYour Balance is : " << clientData.accountBalance;

	cout << "\n\n";
}


bool funcFindClientByAccountNumberAndPINCode(string accountNumber, string pinCode, stClientData& clientData) {

	vector <stClientData> vClientData = funcLoadDataFromFile(fileName);

	for (stClientData& c : vClientData) {
		if (accountNumber == c.accountNumber && pinCode == c.pinCode) {
			clientData = c;
			return true;
		}
	}
	return false;
}


void funcLoginScreen(stClientData &clientData) {

	string accountNumber;
	string pinCode;

	while (true) {
		accountNumber = funcReadAccountNumber();
		pinCode = funcReadPINCode();

		if (funcFindClientByAccountNumberAndPINCode(accountNumber, pinCode, clientData)) {
			cout << "\nLogin Successfully.\n";
			cout << "Press Any Key To Go To Main Menu...\n";
			system("pause>0");
			return;
		}
		else {
			cout << "\n";
			cout << "Invalid Account Number/PIN Code !!\n";
		}
	}
}



short funcShowATMMenu() {

	short choice;

	cout << "============================================\n";
	cout << "\t   ATM Main Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposite.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "============================================\n";

	cout << "Choose what do you want to do? [1-5] : ";
	cin >> choice;

	return choice;
}


void funcPerformATMMenuOption(short choice, stClientData &clientData) {

	while (true) {

		switch (choice) {

		case 1: {
			system("cls");
			cout << "=======================================\n";
			cout << "\t   Quick Withdraw Screen\n";
			cout << "=======================================\n";
			funcQuickWithdraw(clientData);
			cout << "\nPress any key to go back to Main Menu...";
			system("pause>0");

		} break;

		case 2: {
			system("cls");
			cout << "=======================================\n";
			cout << "\t  Normal Withdraw Screen\n";
			cout << "=======================================\n";
			funcNormalWithdraw(clientData);
			cout << "\n any key to go back to Main Menu...";
			system("pause>0");

		} break;

		case 3: {
			system("cls");
			cout << "=======================================\n";
			cout << "\t  Deposite Screen\n";
			cout << "=======================================\n";
			funcDepositeScreen(clientData);
			cout << "\nPress any key to go back to Main Menu...";
			system("pause>0");
		} break;


		case 4: {
			system("cls");
			cout << "=======================================\n";
			cout << "\t   Check Balance Screen\n";
			cout << "=======================================\n";
			funcCheckBalanceScreen(clientData);
			cout << "\nPress any key to go back to Main Menu...";
			system("pause>0");
		} break;


		case 5: {
			system("cls");
			cout << "\n--------------------------\n";
			cout << "\t Login Screen\n";
			cout << "--------------------------\n";
			//funcLoginScreen();
			return;
		}break;
		}
		system("cls");
		choice = funcShowATMMenu();
	}
}


void funcFirstScreen() {

	while (true) {
		stClientData clientData;
		system("cls");
		cout << "\n--------------------------\n";
		cout << "\t Login Screen\n";
		cout << "--------------------------\n";
		funcLoginScreen(clientData);
		system("cls");
		short choice = funcShowATMMenu();
		funcPerformATMMenuOption(choice, clientData);
	}
}


int main() {

	funcFirstScreen();
}
