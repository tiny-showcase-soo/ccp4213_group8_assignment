#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;

// string splitter func
queue <string> splitByComma (string& sentence) {
    string extract;
    queue <string> result;
    stringstream converted(sentence);
    while (getline(converted, extract, ',')) {
        result.push(extract);
    }
    return result;
}

// appointment menus
struct app1 {
    string sp_name = "General Consultation";
    float sp_price = 120.50;
};
struct app2 {
    string sp_name = "Chronic Disease Appointment";
    float sp_price = 175.00;
};
struct app3 {
    string sp_name = "Preventive Care Visit";
    float sp_price = 20.59;
};
struct app4 {
    string sp_name = "Specialist Referral Appointment";
    float sp_price = 225.60;
};
struct app5 {
    string sp_name = "Pediatric Check-Up";
    float sp_price = 20.00;
};
struct app6 {
    string sp_name = "Prenatal Appointment";
    float sp_price = 110.00;
};
struct app7 {
    string sp_name = "Mental Health Session";
    float sp_price = 100.99;
};

struct Node {
    int id;
    string type;
    string date;
    string name;
    float price;
    Node* prev;
    Node* next;
};

// all actions goes here
class Appointment {

    fstream main_data;
    fstream temp_data;
    Node* main_node;

    public:
    // constructor, welcome msg
        Appointment () {
            cout << "------------------------------------" << endl;
            cout << "WELCOME, BOOK YOUR APPOINTMENT HERE!" << endl;
            cout << "------------------------------------" << endl << endl;

            main_data.open("appointments.txt", ios::in);

            if (!main_data.is_open()) {
                cout << "Sorry, the system is unable to access database." << endl;
            }
            if (!temp_data.is_open()) {
                cout << "Sorry, the system is unable to configure database." << endl;
            }

            // load Nodes
            main_data.clear();
            main_data.seekg(0);
            string extract;
            queue <string> load;
            while (getline(main_data, extract)) {
                load = splitByComma(extract);

                Node* new_node = new Node();
                new_node->id = stoi(load.front());
                load.pop();
                new_node->type = load.front();
                load.pop();
                new_node->date = load.front();
                load.pop();
                new_node->name = load.front();
                load.pop();
                new_node->price = stof(load.front());
                load.pop();
                new_node->next = nullptr;
                if (!main_node) {
                    new_node->prev = nullptr;
                    main_node = new_node;
                } else if (main_node) {
                    Node* temp = main_node;
                    while (temp->next != nullptr) {
                        temp = temp->next;
                    }
                    new_node->prev = temp;
                    temp->next = new_node;
                }
            }

            main_data.close();
        }

    // Add Node and to file (fake database: type, date, id, name, price)
        void Add () {
            // init file
            main_data.open("appointments.txt", ios::out | ios::app);

            // init random
            srand(time(0));

            // init var
            int choice;
            string type;
            string date;
            int id = rand();
            string name;
            float price;

            // init appointments
            app1 a1;
            app2 a2;
            app3 a3;
            app4 a4;
            app5 a5;
            app6 a6;
            app7 a7;

            cout << "\nPlease select type of appointment: " << endl;
            cout << "1) " << a1.sp_name << endl;
            cout << "2) " << a2.sp_name << endl;
            cout << "3) " << a3.sp_name << endl;
            cout << "4) " << a4.sp_name << endl;
            cout << "5) " << a5.sp_name << endl;
            cout << "6) " << a6.sp_name << endl;
            cout << "7) " << a7.sp_name << endl << endl;

            cout << "Your Response: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    type = a1.sp_name;
                    price = a1.sp_price;
                    break;
                case 2:
                    type = a2.sp_name;
                    price = a2.sp_price;
                    break;
                case 3:
                    type = a3.sp_name;
                    price = a3.sp_price;
                    break;
                case 4:
                    type = a4.sp_name;
                    price = a4.sp_price;
                    break;
                case 5:
                    type = a5.sp_name;
                    price = a5.sp_price;
                    break;
                case 6:
                    type = a6.sp_name;
                    price = a6.sp_price;
                    break;
                case 7:
                    type = a7.sp_name;
                    price = a7.sp_price;
                    break;
                default:
                    cout << "Invalid input." << endl;
                    break;
            }

            cout << "\nPlease enter your name: ";
            getline(cin, name);

            cout << "\nPlease enter date of visit: ";
            getline(cin, date);

            main_data << id << "," << type << "," << date << "," << name << "," << price << endl;

            Node* new_node = new Node();
            new_node->id = id;
            new_node->type = type;
            new_node->date = date;
            new_node->name = name;
            new_node->price = price;
            new_node->next = nullptr;
            if (!main_node) {
                new_node->prev = nullptr;
                main_node = new_node;
            } else if (main_node) {
                Node* temp = main_node;
                while (temp->next != nullptr) {
                    temp = temp->next;
                }
                new_node->prev = temp;
                temp->next = new_node;
            }

            main_data.close();

            cout << "\nAppointment successfully added!" << endl;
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

    // destructor (Not needed yet)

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

