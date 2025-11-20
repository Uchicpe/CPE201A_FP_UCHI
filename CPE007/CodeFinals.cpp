#include <iostream>
#include <fstream>
#include <windows.h>
#include <cstdio>
#include <string>
#include <limits>
using namespace std;

struct visitorR {
    string name;
    string email;
    string phoneNumber;
    string dateOfVisit;
    string timeIn;
};

struct admin {
    string username;
    string password;
    string userCode = "admin";
    string passCode = "admin";
};

void clearScreen();

int main() {

    system("Color F0");
    int choice, choice1, choice2;
    admin admin;
    // used c_str() (ifstream takes a const char*, not a string pre-C++11.)
    string filename; //for "name.txt" variable


    do {
    cout << "\n-----SCHOOL VISIT LOG-----" << endl;
    cout << "|    1. Visitor          |" << endl;
    cout << "|    2. Admin            |" << endl;
    cout << "|    3. Exit             |" << endl;
    cout << "--------------------------" << endl;
    cout << "    Enter: ";
    cin >> choice;
    clearScreen();

        switch(choice) {
        case 1:
        do {
            cout << "\n-----------VISITOR'S LOG----------" << endl;
            cout << "|    4. Create Record            |" << endl;
            cout << "|    5. Return                   |" << endl;
            cout << "----------------------------------" << endl;
            cout << "    Enter: ";
            cin >> choice1;
            clearScreen();
            
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice1) {
            case 4: {	
            cout << "\n--------------------------ADD RECORD---------------------------" << endl;
            cout << "|| Name || Email || Phone Number || Date of Visit || Time In ||" << endl;
            cout << "---------------------------------------------------------------" << endl;
            
            cout << "\nEnter File Name: ";
            getline(cin, filename);
            ofstream outputFile(filename.c_str());
            visitorR data;
            
            cout << "\nEnter full name: ";
            getline(cin, data.name);

            cout << "Enter email: ";
            getline(cin, data.email);

            cout << "Enter phone number: ";
            getline(cin, data.phoneNumber);

            cout << "Enter date of visit (MM/DD/YY): ";
            getline(cin, data.dateOfVisit);

            cout << "Enter time in (HH:MM AM/PM): ";
            getline(cin, data.timeIn);
            
            outputFile << data.name << endl;
            outputFile << data.email << endl;
            outputFile << data.phoneNumber << endl;
            outputFile << data.dateOfVisit << endl;
            outputFile << data.timeIn << endl;
            
            outputFile.close();
            cout << "Record added successfully." << endl;
            break;
            }	//for case 4
            
            case 5: {
                clearScreen();	
                break;
            }	//case 5 closing bracket

            default: {
            	
                break;
            }
        }	//for switch (choice1)
        } while (choice1!=5);
        break;
            
    	case 2:
    	do {
        cout << "\n------ADMIN LOG IN-------" << endl;
        cout << "Enter Admin Username: ";
        cin >> admin.username;
        cout << "Enter Password: ";
        cin >> admin.password;
        if ((admin.username!= admin.userCode) && (admin.password!= admin.passCode)) {
            cout << "Invalid Username or Password";

        } else {
            cout << "Admin Log In Successfully" << endl;
            break;
        	}
        } while ((admin.username!= admin.userCode) && (admin.password!= admin.passCode));
        clearScreen();

        do {
            cout << "\n-----------ADMIN'S LOG-------------" << endl;
            cout << "|        6. Search by Name        |" << endl;
            cout << "|        7. Delete Visitor Record |" << endl;
            cout << "|        8. Return                |" << endl;
            cout << "-----------------------------------" << endl;
            cout << "    Enter: ";
            cin >> choice2;
            
            if(cin.fail()) {
            	cout << "\nInvalid menu choice. Please select 6, 7, or 8.\n" << endl;
            	cin.clear();
            	cin.ignore(numeric_limits<streamsize>::max(), '\n');
            	system("pause");
            	clearScreen();
            	continue;
			}
            
            clearScreen();

        switch (choice2) {
            case 6: {	
            cout << "Enter Name: ";
            cin >> filename;

		    ifstream myFile(filename.c_str());
		
		    if (!myFile.is_open()) {
	        cerr << "Error: Couldn't find " << "'" << filename << "'" << endl;
	        break;
	        return 1;
   			}
			string line;
			cout << "Record '" << filename << "' found." << "\n" <<endl;
			while (getline(myFile, line)) {
				
			    cout << "|	" << line << "		|" << endl;
			}
			myFile.close();
			} //for case 6 
			break;

            case 7: {
            int status = remove(filename.c_str());
            cout << "Enter Name to Delete: ";
            cin >> filename;
		
		    if (status != 0) {
		        perror("Error deleting file");
		    } else {
		        cout << "Record '" << filename << "' deleted successfully." << endl;
		        cout << "\n...Enter to continue..." << endl;
            	cin.get();
		    	}
			}	//for case 7
			break;
		    
            case 8:
            clearScreen();	
            break;

            default:
            	//cout << "Invalid menu choice. Please select 6, 7, or 8" << endl;
            	//system("pause");
                break;
        } //for switch (choice2)
        } while (choice2!= 8);
        break; //for case 2
            
    	case 3:
        cout<<"\nExiting Program..."<<endl;
        return 0;

        default:
        cout<<"Invalid menu choice."<<endl;	
        break;
        } //for switch (choice)
    } while (choice!= 3);
    return 0;
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        cout << "\033[2J\033[1;1H";
    #endif
}
