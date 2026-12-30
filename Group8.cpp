#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// Splits a comma-separated string into a queue of strings
queue <string> splitByComma (string& sentence) {
    string extract;
    queue <string> result;
    stringstream converted(sentence);
    while (getline(converted, extract, ',')) {
        result.push(extract);
    }
    return result;
}

// Prompts the user for an integer input with validation
int getIntInput(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[!] Invalid input. Please enter a number: ";
    }
    cin.ignore();
    return value;
}

// Appointment type structures with default names and prices
struct app1 { string sp_name = "General Consultation"; float sp_price = 120.50; } a1;
struct app2 { string sp_name = "Chronic Disease Appointment"; float sp_price = 175.00; } a2;
struct app3 { string sp_name = "Preventive Care Visit"; float sp_price = 20.59; } a3;
struct app4 { string sp_name = "Specialist Referral Appointment"; float sp_price = 225.60; } a4;
struct app5 { string sp_name = "Pediatric Check-Up"; float sp_price = 20.00; } a5;
struct app6 { string sp_name = "Prenatal Appointment"; float sp_price = 110.00; } a6;
struct app7 { string sp_name = "Mental Health Session"; float sp_price = 100.99; } a7;

// Doubly linked list node for appointments
struct Node {
    int id;
    string type;
    string date;
    string name;
    float price;
    string user_id;
    Node* prev;
    Node* next;
};

// Main Appointment class handling all appointment operations
class Appointment {
    fstream main_data;      // File stream for appointments.txt
    fstream temp_data;      // File stream for temp.txt (used in edit/delete)
    ifstream user_data;     // File stream for current_user.txt
    ifstream users_data;    // File stream for users.txt
    Node* main_node;        // Head pointer for the linked list

public:
    // Constructor: Loads appointments from file into linked list
    Appointment () {
        cout << "==================================================" << endl;
        cout << "        Welcome to the Appointment System         " << endl;
        cout << "==================================================" << endl << endl;

        main_data.open("appointments.txt", ios::in);
        if (!main_data.is_open()) return;

        main_data.clear();
        main_data.seekg(0);
        string extract;
        queue <string> load;
        while (getline(main_data, extract)) {
            load = splitByComma(extract);
            if (load.size() < 6) continue; // Skip malformed lines

            // Create and populate a new node
            Node* new_node = new Node();
            new_node->id = stoi(load.front()); load.pop();
            new_node->type = load.front(); load.pop();
            new_node->date = load.front(); load.pop();
            new_node->name = load.front(); load.pop();
            new_node->price = stof(load.front()); load.pop();
            new_node->user_id = load.front(); load.pop();
            new_node->next = nullptr;

            // Insert node at the end of the list
            if (!main_node) {
                new_node->prev = nullptr;
                main_node = new_node;
            } else {
                Node* temp = main_node;
                while (temp->next != nullptr) temp = temp->next;
                new_node->prev = temp;
                temp->next = new_node;
            }
        }
        main_data.close();
    }

    // Adds a new appointment (to file and linked list)
    void Add () {
        main_data.open("appointments.txt", ios::out | ios::app);
        user_data.open("current_user.txt", ios::in);

        srand(time(0));
        string name, user_id, setup_userData;
        int choice, id = rand();
        string type, date;
        float price;

        // Get current user's name and ID
        queue <string> userData;
        if (getline(user_data, setup_userData)) {
            userData = splitByComma(setup_userData);
            if (!userData.empty()) { user_id = userData.front(); userData.pop(); }
            if (!userData.empty()) { name = userData.front(); }
        }
        user_data.close();

        // Prompt for appointment type
        cout << "\n--------------------------------------------------" << endl;
        cout << "Add New Appointment" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "Please select the type of appointment:" << endl;
        cout << " 1) " << a1.sp_name << endl;
        cout << " 2) " << a2.sp_name << endl;
        cout << " 3) " << a3.sp_name << endl;
        cout << " 4) " << a4.sp_name << endl;
        cout << " 5) " << a5.sp_name << endl;
        cout << " 6) " << a6.sp_name << endl;
        cout << " 7) " << a7.sp_name << endl;
        cout << "--------------------------------------------------" << endl;
        choice = getIntInput("Enter your choice (1-7): ");

        // Set appointment type and price based on choice
        switch (choice) {
            case 1: type = a1.sp_name; price = a1.sp_price; break;
            case 2: type = a2.sp_name; price = a2.sp_price; break;
            case 3: type = a3.sp_name; price = a3.sp_price; break;
            case 4: type = a4.sp_name; price = a4.sp_price; break;
            case 5: type = a5.sp_name; price = a5.sp_price; break;
            case 6: type = a6.sp_name; price = a6.sp_price; break;
            case 7: type = a7.sp_name; price = a7.sp_price; break;
            default: cout << "[!] Invalid input. Appointment not added." << endl; main_data.close(); return;
        }

        // Prompt for and validate date input
        do {
            cout << "Enter the date of your appointment (dd-mm-yyyy): ";
            getline(cin, date);
            if (date.length() != 10 || date[2] != '-' || date[5] != '-') {
                cout << "[!] Invalid date format. Please use dd-mm-yyyy." << endl;
                continue;
            }
            int day = stoi(date.substr(0, 2));
            int month = stoi(date.substr(3, 2));
            int year = stoi(date.substr(6, 4));
            if (day < 1 || day > 31) { cout << "[!] Invalid day. Please enter a value between 01 and 31." << endl; continue; }
            if (month < 1 || month > 12) { cout << "[!] Invalid month. Please enter a value between 01 and 12." << endl; continue; }
            if (year < 2025 || year > 2100) { cout << "[!] Invalid year. Please enter a year between 2025 and 2100." << endl; continue; }
            break;
        } while (true);

        // Write new appointment to file
        main_data << id << "," << type << "," << date << "," << name << "," << price << "," << user_id << endl;

        // Add new appointment to linked list
        Node* new_node = new Node();
        new_node->id = id;
        new_node->type = type;
        new_node->date = date;
        new_node->name = name;
        new_node->price = price;
        new_node->user_id = user_id;
        new_node->next = nullptr;
        if (!main_node) {
            new_node->prev = nullptr;
            main_node = new_node;
        } else {
            Node* temp = main_node;
            while (temp->next != nullptr) temp = temp->next;
            new_node->prev = temp;
            temp->next = new_node;
        }
        main_data.close();

        // Confirmation message
        cout << "\n[OK] Appointment successfully added!" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << setw(25) << left << "Appointment ID:" << id << endl;
        cout << setw(25) << left << "Type:" << type << endl;
        cout << setw(25) << left << "Date:" << date << endl;
        cout << setw(25) << left << "Price:" << "RM " << price << endl;
        cout << "--------------------------------------------------" << endl;
    }

    // Edit Node and to file
    void Edit () {
        adminEdit:

        temp_data.open("temp.txt", ios::out);
        user_data.open("current_user.txt", ios::in);
        users_data.open("users.txt", ios::in);

        string id, name, user_id;
        int choice1, choice2;
        string new_type, new_date;
        float new_price = 0;

        string extract_check_admin;
        queue <string> check_admin_data;
        getline(user_data, extract_check_admin);
        check_admin_data = splitByComma(extract_check_admin);
        for (int i = 0; i < 2; i++) {
            check_admin_data.pop();
        }
        if (check_admin_data.front() == "patient") {
            string setup_userData;
            queue <string> userData;

            user_data.clear();
            user_data.seekg(0);

            getline(user_data, setup_userData);
            userData = splitByComma(setup_userData);
            user_id = userData.front(); userData.pop();
            name = userData.front();
        } else if (check_admin_data.front() == "admin") {
            cout << "\nPlease enter the user ID: ";
            getline(cin, user_id);

            string extract_changing_user;
            queue <string> changing_user_data;
            bool toggle = false;
            while (getline(users_data, extract_changing_user)) {
                changing_user_data = splitByComma(extract_changing_user);
                if (!changing_user_data.empty() && changing_user_data.front() == user_id) {
                    toggle = true;
                    break;
                }
            }

            if (toggle) {
                user_id = changing_user_data.front(); changing_user_data.pop();
                name = changing_user_data.front();
            } else {
                cout << "\nUser not found. Please try again." << endl;
                users_data.close();
                user_data.close();
                goto adminEdit;
            }
        }
        users_data.close();
        user_data.close();

        user_no_app:
        notfound:

        main_data.open("appointments.txt", ios::in);

        cout << "\nPlease enter appointment ID to proceed: ";
        getline(cin, id);

        string checker_extract;
        queue <string> checker_data;
        while (getline(main_data, checker_extract)) {
            checker_data = splitByComma(checker_extract);
            if (checker_data.front() == id) {
                goto found;
            }
        }

        cout << "\nAPPOINTMENT NOT FOUND" << endl;
        main_data.close();
        goto notfound;

        found:

        queue <string> test_checker_data = checker_data;
        for (int i = 0; i < 5; i++) {
            test_checker_data.pop();
        }
        if (test_checker_data.front() != user_id) {
            cout << "User do not have this appointment. Please try again." << endl;
            goto user_no_app;
        }

        cout << "\nWhat would you like to update in your appointment?" << endl;
        cout << "1) Appointment Type" << endl;
        cout << "2) Date of Appointment" << endl << endl;
        cout << "Your Response: ";
        cin >> choice1;
        cin.ignore();

        Node* temp = main_node;
        int day, month, year;
        bool err_toggle = false;
        while (temp != nullptr) {
            if (stoi(id) == temp->id) {
                switch (choice1) {
                    case 1:
                        cout << "\nPlease select new appointment type: " << endl;
                        cout << "1) " << a1.sp_name << endl;
                        cout << "2) " << a2.sp_name << endl;
                        cout << "3) " << a3.sp_name << endl;
                        cout << "4) " << a4.sp_name << endl;
                        cout << "5) " << a5.sp_name << endl;
                        cout << "6) " << a6.sp_name << endl;
                        cout << "7) " << a7.sp_name << endl << endl;
                        cout << "Your Response: ";
                        cin >> choice2;
                        cin.ignore();

                        switch (choice2) {
                            case 1:
                                new_type = a1.sp_name;
                                temp->type = new_type;
                                new_price = a1.sp_price;
                                temp->price = new_price;
                                break;
                            case 2:
                                new_type = a2.sp_name;
                                temp->type = new_type;
                                new_price = a2.sp_price;
                                temp->price = new_price;
                                break;
                            case 3:
                                new_type = a3.sp_name;
                                temp->type = new_type;
                                new_price = a3.sp_price;
                                temp->price = new_price;
                                break;
                            case 4:
                                new_type = a4.sp_name;
                                temp->type = new_type;
                                new_price = a4.sp_price;
                                temp->price = new_price;
                                break;
                            case 5:
                                new_type = a5.sp_name;
                                temp->type = new_type;
                                new_price = a5.sp_price;
                                temp->price = new_price;
                                break;
                            case 6:
                                new_type = a6.sp_name;
                                temp->type = new_type;
                                new_price = a6.sp_price;
                                temp->price = new_price;
                                break;
                            case 7:
                                new_type = a7.sp_name;
                                temp->type = new_type;
                                new_price = a7.sp_price;
                                temp->price = new_price;
                                break;
                            default:
                                cout << "Invalid input." << endl;
                                break;
                        }

                        break;

                    case 2:
                        wrong_date:

                        cout << "\nPlease enter the new date: ";
                        getline(cin, new_date);

                        if (new_date.length() != 10 || new_date[2] != '-' || new_date[5] != '-')
                        {
                            cout << "Invalid date format. Please use dd-mm-yyyy." << endl;
                            err_toggle = true;
                        }
                        else
                        {
                            day = stoi(new_date.substr(0, 2));
                            month = stoi(new_date.substr(3, 2));
                            year = stoi(new_date.substr(6, 4));
                            
                            if (day < 1 || day > 31) 
                            {
                                cout << "Invalid day. Please enter a value between 01 and 31." << endl;
                                err_toggle = true;
                            }

                            if (month < 1 || month > 12) 
                            {
                                cout << "Invalid month. Please enter a value between 01 and 12." << endl;
                                err_toggle = true;
                            }

                            if (year < 2025 || year > 2100) 
                            {
                                cout << "Invalid year. Please enter a year between 2025 and 2100." << endl;
                                err_toggle = true;
                            }
                        }

                        if (err_toggle == true) {
                            goto wrong_date;
                        }

                        temp->date = new_date;

                        break;
                    
                    default:
                        cout << "\nInvalid input." << endl;
                        break;
                }
                break;
            }
            temp = temp->next;
        }

        main_data.clear();
        main_data.seekg(0);
        string extract;
        queue <string> data;
        while (getline(main_data, extract)) {
            data = splitByComma(extract);

            if (data.front() != id) {
                temp_data << extract << endl; 
            } else {
                string same_id = data.front(); data.pop();
                string type = data.front(); data.pop();
                string date = data.front(); data.pop(); data.pop();
                string price = data.front(); data.pop();

                string out_type = !new_type.empty() ? new_type : type;
                string out_date = !new_date.empty() ? new_date : date;
                float  out_price = new_price != 0 ? new_price : stof(price);

                temp_data << same_id << "," << out_type << "," << out_date << "," << name << "," << out_price << "," << user_id << endl;
            
                cout << "\nNEW APPOINTMENT DETAILS" << endl;
                cout << "--------------------------" << endl;
                cout << setw(25) << left << "Appointment ID: " << same_id << endl;
                cout << setw(25) << left << "Appointment Type: " << out_type << endl;
                cout << setw(25) << left << "Appointment Date: " << out_date << endl;
                cout << setw(25) << left << "Appointment Price: " << "RM " << out_price << endl;
            }
        }

        main_data.close();
        temp_data.close();

        remove("appointments.txt");
        rename("temp.txt", "appointments.txt");
    }

    // Delete Node and from file
    void Delete ()
    {
        wrong_id:

        string delete_id, user_id;
        bool found = false, is_admin = false;

        user_data.open("current_user.txt", ios::in);
        string check_admin;
        queue <string> admin_data;
        getline(user_data, check_admin);
        admin_data = splitByComma(check_admin);
        user_id = admin_data.front();
        for (int i = 0; i < 2; i++) admin_data.pop();
        if (admin_data.front() == "admin") is_admin = true;
        user_data.close();

        cout << "\nPlease enter the Appointment ID to delete: ";
        getline(cin, delete_id);

        main_data.open("appointments.txt", ios::in); // Open the main file for reading
        temp_data.open("temp.txt", ios::out); // Open a temporary file for writing

        // Check if files opened successfully
        if (!main_data || !temp_data) 
        {
            cout << "File error." << endl;
            return;
        }

        // Read main file and write temporary file, skipping the line with the ID to delete
        string line; 
        queue<string> parts; 
        while (getline(main_data, line)) 
        {
            parts = splitByComma(line);
            string current_id = parts.front();
            for (int i = 0; i < 5; i++) {
                parts.pop();
            }
            string check_user_id = parts.front();

            if (current_id != delete_id) {
                temp_data << line << endl;
            } else {
                found = true;
                if (!is_admin && user_id != check_user_id) {
                    cout << "Sorry, you are not allowed to modify this appointment." << endl;
                    main_data.close();
                    temp_data.close();
                    goto wrong_id;
                }
            }
        }

        main_data.close();
        temp_data.close();

        // Replace the main file with the temporary file
        remove("appointments.txt"); 
        rename("temp.txt", "appointments.txt"); 

        // Output result: If the appointment was found and deleted
        if (found) 
        {
            cout << "Appointment " << delete_id << " deleted successfully." << endl;
        } else {
            cout << "No appointment found with ID " << delete_id << ". Kindly check the ID and try again." << endl;
        }

        // Traverse the linked list to find the node with the matching ID
        Node* temp = main_node; 
        while (temp != nullptr) 
        {
            if (temp->id == stoi(delete_id))
            {
                if (temp->prev) temp->prev->next = temp->next;
                if (temp->next) temp->next->prev = temp->prev;
                if (temp == main_node) main_node = temp->next;
                delete temp;
                break;
            }
            temp = temp->next; 
        }
    }

   // Helper function to convert string to lowercase for case-insensitive comparison
    string toLower(string str)
    {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }

    // Search appointment by ID in the linked list
    void Search()
    {
        // Read current user's status
        user_data.open("current_user.txt", ios::in);
        string user_info;
        queue<string> user_data_queue;
        getline(user_data, user_info);
        user_data_queue = splitByComma(user_info);
        string current_user_id = user_data_queue.front();
        user_data_queue.pop();
        string current_username = user_data_queue.front();
        user_data_queue.pop();
        string user_status = user_data_queue.front();
        user_data.close();

        // Check if the appointment list is empty
        if (!main_node)
        {
            cout << "\n===============================================" << endl;
            cout << "There are no appointments in the system now." << endl;
            cout << "===============================================\n"
                 << endl;
            return;
        }

        int searchID;
        cout << "Enter appointment ID to search: ";
        cin >> searchID;
        cin.ignore();

        // Traverse the linked list to find the appointment
        Node *current = main_node;
        bool found = false;

        while (current != nullptr)
        {
            if (current->id == searchID)
            {
                // For regular users, only show appointments that belong to them
                if (user_status == "patient" && current->user_id != current_user_id)
                {
                    break; // Skip this appointment and continue searching
                }

                found = true;
                // Display the found appointment with formatted output
                cout << "\nAppointment found!" << endl;
                cout << "-------------------------------------------------------------------------------------------------------" << endl;
                cout << left << setw(10) << "ID"
                     << setw(50) << "Type"
                     << setw(15) << "Date"
                     << setw(20) << "Name"
                     << setw(10) << "Price" << endl;
                cout << "-------------------------------------------------------------------------------------------------------" << endl;

                cout << left << setw(10) << current->id
                     << setw(50) << current->type
                     << setw(15) << current->date
                     << setw(20) << current->name
                     << setw(10) << fixed << setprecision(2) << current->price << endl;
                cout << "-------------------------------------------------------------------------------------------------------" << endl;
                break;
            }
            current = current->next;
        }

        if (!found)
        {
            cout << "\n===============================================" << endl;
            cout << "No appointment found with ID " << searchID << "." << endl;
            cout << "===============================================\n"
                 << endl;
        }
    }

    // Display all appointments or filter by username
    void Display()
    {
        // Read current user's status
        user_data.open("current_user.txt", ios::in);
        string user_info;
        queue<string> user_data_queue;
        getline(user_data, user_info);
        user_data_queue = splitByComma(user_info);
        string current_user_id = user_data_queue.front();
        user_data_queue.pop();
        string current_username = user_data_queue.front();
        user_data_queue.pop();
        string user_status = user_data_queue.front();
        user_data.close();

        // Check if the appointment list is empty first
        if (!main_node)
        {
            cout << "\n===============================================" << endl;
            cout << "There are no appointments in the system now." << endl;
            cout << "===============================================\n"
                 << endl;
            return;
        }

        int choice;
        string username;

        if (user_status == "admin")
        {
            // Admin gets both options
            cout << "Display Options:\n";
            cout << "1. Display all\n";
            cout << "2. Display by username\n";
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

            if (choice == 2)
            {
                cout << "Enter username: ";
                getline(cin, username);
            }
        }
        else
        {
            // Regular users only see their own appointments
            choice = 1; // Force choice to 1 for regular users
        }

        // Create vector to store appointments for sorting
        vector<Node *> appointments;
        Node *current = main_node;

        // Collect appointments based on user's choice and role
        while (current != nullptr)
        {
            if (user_status == "admin")
            {
                // Admin can see all appointments or filter by username
                if (choice == 1 || (choice == 2 && toLower(current->name) == toLower(username)))
                {
                    appointments.push_back(current);
                }
            }
            else
            {
                // Regular users can only see their own appointments
                if (current->user_id == current_user_id)
                {
                    appointments.push_back(current);
                }
            }
            current = current->next;
        }

        if (appointments.empty())
        {
            if (user_status == "admin")
            {
                cout << "\n===============================================" << endl;
                cout << "No appointments found." << endl;
                cout << "===============================================\n"
                     << endl;
            }
            else
            {
                cout << "\n===============================================" << endl;
                cout << "You have no appointments." << endl;
                cout << "===============================================\n"
                     << endl;
            }
            return;
        }

        // Sort appointments by ID using Selection Sort
        for (int i = 0; i < appointments.size() - 1; i++)
        {
            int min_idx = i;
            for (int j = i + 1; j < appointments.size(); j++)
            {
                if (appointments[j]->id < appointments[min_idx]->id)
                {
                    min_idx = j;
                }
            }
            // Swap if minimum element is not at current position
            if (min_idx != i)
            {
                Node *temp = appointments[i];
                appointments[i] = appointments[min_idx];
                appointments[min_idx] = temp;
            }
        }

        // Display header based on user's role
        if (user_status == "admin")
        {
            if (choice == 1)
            {
                cout << "\nBelow are all appointments in the system:" << endl;
            }
            else
            {
                cout << "\nAppointments found for user " << username << ":" << endl;
            }
        }
        else
        {
            cout << "\nBelow are your appointments:" << endl;
        }

        // Display the formatted table header
        cout << "-------------------------------------------------------------------------------------------------------" << endl;
        cout << left << setw(10) << "ID"
             << setw(50) << "Type"
             << setw(15) << "Date"
             << setw(20) << "Name"
             << setw(10) << "Price" << endl;
        cout << "-------------------------------------------------------------------------------------------------------" << endl;

        // Display each appointment with formatted output
        for (auto appointment : appointments)
        {
            cout << left << setw(10) << appointment->id
                 << setw(50) << appointment->type
                 << setw(15) << appointment->date
                 << setw(20) << appointment->name
                 << setw(10) << fixed << setprecision(2) << appointment->price << endl;
        }
        cout << "-------------------------------------------------------------------------------------------------------" << endl;
    }

    // destructor (Not needed yet)

} App;

// Handles user authentication (login/register)
bool Auth () {
    fstream users_file;
    fstream user_file;

    again1:
    again2:
    again3:

    users_file.open("users.txt", ios::out | ios::in | ios::app);
    user_file.open("current_user.txt", ios::out | ios::trunc);

    int choice;
    string password, username, user_id;
    bool toggle = false;

    // Authentication menu
    cout << "--------------------------------------------------" << endl;
    cout << "Authentication" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << " 1) Login" << endl;
    cout << " 2) Register" << endl;
    cout << "--------------------------------------------------" << endl;
    choice = getIntInput("Enter your choice (1-2): ");
    cout << endl;

    users_file.clear();
    users_file.seekg(0);

    if (choice == 1) {
        // Login flow
        cout << "Enter your ID: ";
        getline(cin, user_id);
        cout << "Enter your password: ";
        getline(cin, password);
        cout << endl;

        string extract;
        queue <string> data;
        string check_id, check_password, status;
        while (getline(users_file, extract)) {
            data = splitByComma(extract);
            if (data.size() < 4) continue;
            check_id = data.front(); data.pop();
            username = data.front(); data.pop();
            check_password = data.front(); data.pop();
            status = data.front();

            if (user_id == check_id && password == check_password) {
                // Write current user info for session
                user_file << check_id << "," << username << "," << status << endl;
                users_file.close();
                user_file.close();
                cout << "\n[OK] Login successful. Welcome, " << username << "!" << endl << endl;
                return true;
            }
        }

        cout << "[!] Incorrect ID or password. Please try again." << endl << endl;
        users_file.close();
        user_file.close();
        goto again1;
    }
    else if (choice == 2) {
        // Registration flow
        cout << "Enter your ID: ";
        getline(cin, user_id);
        cout << "Enter your username: ";
        getline(cin, username);
        cout << "Enter your password: ";
        getline(cin, password);
        cout << endl;

        string extract;
        queue <string> data;
        string check_id, check_username, status;
        while (getline(users_file, extract)) {
            data = splitByComma(extract);
            if (data.size() < 2) continue;
            check_id = data.front(); data.pop();
            check_username = data.front();

            if (user_id == check_id || username == check_username) {
                toggle = true;
                break;
            }
        }

        if (toggle == true) {
            cout << "[!] The username or ID is already taken. Please try again." << endl << endl;
            users_file.close();
            user_file.close();
            goto again2;
        }
        else {
            statusAgain:

            int choice = 1;
            int admin_count = 0;
            int max_admin = 2;
            string status;

            users_file.clear();
            users_file.seekg(0);

            // Count current admins
            string extract_admin;
            queue <string> admin_data;
            while (getline(users_file, extract_admin)) {
                admin_data = splitByComma(extract_admin);
                for (int i = 0; i < 3 && !admin_data.empty(); i++) admin_data.pop();
                if (!admin_data.empty() && admin_data.front() == "admin") {
                    ++admin_count;
                }
            }

            // Prompt for status if admin slots available
            if (admin_count < max_admin) {
                cout << "Are you a patient or an admin?\n 1) Patient\n 2) Admin" << endl;
                choice = getIntInput("Enter your choice (1-2): ");
                cout << endl;
            } else if (admin_count >= max_admin) {
                cout << "[!] Maximum number of admins reached. You have been registered as a patient." << endl;
            }

            switch (choice) {
                case 1: status = "patient"; break;
                case 2: status = "admin"; break;
                default: cout << "[!] Invalid input. Please try again." << endl << endl; goto statusAgain;
            }

            // Write new user to file and set as current user
            users_file.clear();
            users_file.seekp(0, ios::end);
            users_file << user_id << "," << username << "," << password << "," << status << endl;
            user_file << user_id << "," << username << "," << status << endl;
            users_file.close();
            user_file.close();
            cout << "\n[OK] Registration successful. Welcome, " << username << "!" << endl << endl;
            return true;
        }
    }
    else {
        cout << "[!] Invalid input. Please try again." << endl << endl;
        users_file.close();
        user_file.close();
        goto again3;
    }

    users_file.close();
    user_file.close();
    return false;
}

// Prompts the user for a main menu action
int Prompt () {
    cout << "--------------------------------------------------" << endl;
    cout << "Main Menu:" << endl;
    cout << " 1) Add Appointment" << endl;
    cout << " 2) Delete Appointment" << endl;
    cout << " 3) Edit Appointment" << endl;
    cout << " 4) Search Appointment" << endl;
    cout << " 5) Display Appointments" << endl;
    cout << " 6) Exit" << endl;
    cout << "--------------------------------------------------" << endl;
    int choice = getIntInput("Please enter your choice (1-6): ");
    return choice;
}

// Calls the appropriate function based on user menu choice
void Evaluation (int (*prompt_func)()) {
    int choice = prompt_func();

    switch (choice) {
        case 1: App.Add(); break;
        case 2: App.Delete(); break;
        case 3: App.Edit(); break;
        case 4: App.Search(); break;
        case 5: App.Display(); break;
        case 6:
            cout << "\n==================================================" << endl;
            cout << "  Thank you for using the Appointment System." << endl;
            cout << "  Have a great day!" << endl;
            cout << "==================================================" << endl;
            exit(0);
            break;
        default:
            cout << "[!] Invalid input. Please select a valid option." << endl;
            break;
    }
}

// Main program loop
int main () {
    char other_request;
    bool authentication = Auth();

    if (authentication == true) {
        do {
            Evaluation(&Prompt);
            do {
                cout << "\nWould you like to perform another operation? (Y/N): ";
                cin >> other_request;
                cin.ignore();
                if (other_request != 'Y' && other_request != 'y' && other_request != 'N' && other_request != 'n') {
                    cout << "[!] Invalid input. Please enter 'Y' or 'N'." << endl;
                }
            } while (other_request != 'Y' && other_request != 'y' && other_request != 'N' && other_request != 'n');
        } while (other_request == 'Y' || other_request == 'y');

        if (other_request == 'N' || other_request == 'n') {
            cout << "\n==================================================" << endl;
            cout << "  Thank you for using the Appointment System." << endl;
            cout << "  Have a great day!" << endl;
            cout << "==================================================" << endl;
        }
    }

#ifdef _WIN32
    system("pause"); // Windows-only; not available in the web (WASM) build
#endif
    return 0;
}
