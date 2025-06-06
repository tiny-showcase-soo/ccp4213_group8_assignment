#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>

using namespace std;

struct Node {
    string name;
    string date;
    int type;
    Node* prev;
    Node* next;
};

// all actions goes here
class Appointment {
    public:
    // constructor, welcome msg
        Appointment () {
            cout << "------------------------------------" << endl;
            cout << "WELCOME, BOOK YOUR APPOINTMENT HERE!" << endl;
            cout << "------------------------------------" << endl << endl;
        }

    // destructor (Not needed yet)

    // Add Node and to file
        void Add () {

        }

    // Delete Node and from file
        void Delete () {

        }

    // Edit Node and to file
        void Edit () {

        }

    // Search Node
        void Search () {

        }

    // Display Node
        void Display () {

        }

}App;

// Prompt main user actions
int Prompt () {
    int choice;
    cout << "Please select one action: " << endl;
    cout << "1) Add appointment. \n2) Delete appointment. \n3) Edit appointment. \n4) Search appointment. \n5) Display appointment." << endl;
    cout << "\nYour Response: ";
    cin >> choice;
    cin.ignore();

    return choice;
}

// Evaluate choice
void Evaluation (int (*prompt_func)()) {
    int choice = prompt_func();

    switch (choice) {
        case 1:
            App.Add();
            break;
        case 2:
            App.Delete();
            break;
        case 3:
            App.Edit();
            break;
        case 4:
            App.Search();
            break;
        case 5:
            App.Display();
            break;
        default:
            cout << "Invalid input." << endl;
            break;
    }
}
 
int main () {
    Evaluation(&Prompt);



    system("pause"); // works only for Window
    return 0;
}

