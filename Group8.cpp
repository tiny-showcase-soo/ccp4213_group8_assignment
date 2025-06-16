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
} a1;
struct app2 {
    string sp_name = "Chronic Disease Appointment"; 
    float sp_price = 175.00;
} a2;
struct app3 {
    string sp_name = "Preventive Care Visit";
    float sp_price = 20.59;
} a3;
struct app4 {
    string sp_name = "Specialist Referral Appointment";
    float sp_price = 225.60;
} a4;
struct app5 {
    string sp_name = "Pediatric Check-Up";
    float sp_price = 20.00;
} a5;
struct app6 {
    string sp_name = "Prenatal Appointment";
    float sp_price = 110.00;
} a6;
struct app7 {
    string sp_name = "Mental Health Session";
    float sp_price = 100.99;
} a7;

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

// all actions goes here
class Appointment {

    fstream main_data;
    fstream temp_data;
    ifstream user_data;
    Node* main_node;

    public:
        // constructor, welcome msg
        Appointment () {
            cout << "------------------------------------" << endl;
            cout << "WELCOME, BOOK YOUR APPOINTMENT HERE!" << endl;
            cout << "------------------------------------" << endl << endl;

            main_data.open("appointments.txt", ios::in);

            // load Nodes
            main_data.clear();
            main_data.seekg(0);
            string extract;
            queue <string> load;
            while (getline(main_data, extract)) {
                load = splitByComma(extract);

                Node* new_node = new Node();
                new_node->id = stoi(load.front()); load.pop();
                new_node->type = load.front(); load.pop();
                new_node->date = load.front(); load.pop();
                new_node->name = load.front(); load.pop();
                new_node->price = stof(load.front()); load.pop();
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

        // Add Node and to file (fake database: type, date, id, name, price, user_id)
        void Add () {
            main_data.open("appointments.txt", ios::out | ios::app);
            user_data.open("current_user.txt", ios::in);

            srand(time(0));

            string name;
            string user_id;

            int choice;
            string type;
            string date;
            int id = rand();
            float price;

            string setup_userData;
            queue <string> userData;
            getline(user_data, setup_userData);
            userData = splitByComma(setup_userData);
            user_id = userData.front(); userData.pop();
            name = userData.front();
            user_data.close();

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
                    return;
            }

            do{
            cout << "\nPlease enter date of visit (dd-mm-yyyy): ";
            getline(cin, date);
            // check if date format is valid
            if (date.length() != 10 || date[2] != '-' || date[5] != '-')
            {
                cout << "Invalid date format. Please use dd-mm-yyyy." << endl;
                continue;
            }
            // Check if day, month, and year are valid
            int day = stoi(date.substr(0, 2));
            int month = stoi(date.substr(3, 2));
            int year = stoi(date.substr(6, 4));
            
            if (day < 1 || day > 31) 
            {
                cout << "Invalid day. Please enter a value between 01 and 31." << endl;
                continue;
            }

            if (month < 1 || month > 12) 
            {
                cout << "Invalid month. Please enter a value between 01 and 12." << endl;
                continue;
            }

            if (year < 2025 || year > 2100) 
            {
                cout << "Invalid year. Please enter a year between 2025 and 2100." << endl;
                continue;
            }
            break; // Exit the loop if the date is valid
            }while(true);

            main_data << id << "," << type << "," << date << "," << name << "," << price << "," << user_id << endl;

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
            } else if (main_node) {
                Node* temp = main_node;
                while (temp->next != nullptr) {
                    temp = temp->next;
                }
                new_node->prev = temp;
                temp->next = new_node;
            }

            main_data.close();

            cout << "\nNEW APPOINTMENT DETAILS" << endl;
            cout << "-------------------------------------" << endl;
            cout << setw(25) << left << "Appointment ID: " << id << endl;
            cout << setw(25) << left << "Appointment Type: " << type << endl;
            cout << setw(25) << left << "Appointment Date: " << date << endl;
            cout << setw(25) << left << "Appointment Price: " << "RM " << price << endl;
            cout << "\nAppointment successfully added!" << endl;
        }

        // Edit Node and to file
        void Edit () {
            main_data.open("appointments.txt", ios::in);
            temp_data.open("temp.txt", ios::out);
            user_data.open("current_user.txt", ios::in);

            string id, name, user_id;
            int choice1, choice2;
            string new_type, new_date;
            float new_price = 0;

            string setup_userData;
            queue <string> userData;
            getline(user_data, setup_userData);
            userData = splitByComma(setup_userData);
            user_id = userData.front(); userData.pop();
            name = userData.front();
            user_data.close();

            notfound:

            cout << "\nPlease enter appointment ID to proceed: ";
            getline(cin, id);

            main_data.clear();
            main_data.seekg(0);
            string checker_extract;
            queue <string> checker_data;
            while (getline(main_data, checker_extract)) {
                checker_data = splitByComma(checker_extract);
                if (checker_data.front() == id) {
                    goto found;
                }
            }

            cout << "\nAPPOINTMENT NOT FOUND" << endl;
            goto notfound;

            found:

            cout << "\nWhat would you like to update in your appointment?" << endl;
            cout << "1) Appointment Type" << endl;
            cout << "2) Date of Appointment" << endl;
            cout << "Your Response: ";
            cin >> choice1;
            cin.ignore();
            cout << endl;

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
                    string date = data.front(); data.pop();
                    string name = data.front(); data.pop();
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
        string delete_id;
        bool found = false;
        string C_userID, C_userName, C_userStatus;

        // Read current user info
        user_data.open("current_user.txt", ios::in);
        if (user_data.is_open()) 
        {
            string user_info;
            getline(user_data, user_info); // Read the user info and store it into user_info
            queue<string> user_parts = splitByComma(user_info); // Split the user info into parts
            C_userID = user_parts.front(); user_parts.pop(); // Set the user ID into current_user_id
            C_userName = user_parts.front(); user_parts.pop(); // Set the username into current_username
            C_userStatus = user_parts.front(); // Set the status into current_status
            user_data.close(); // Close the user data file
        }

        cout << "\nPlease enter the Appointment ID to delete: ";
        getline(cin, delete_id); // Get the appointment ID to delete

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
            parts = splitByComma(line); // Split the line into parts
            string C_id = parts.front(); parts.pop(); 
            parts.pop(); // Skip type
            parts.pop(); // Skip date
            parts.pop(); // Skip name
            parts.pop(); // Skip price
            string appointment_user_id = parts.front(); // Get the user_id of the appointment

            // Allow deletion if user is admin OR if it's their own appointment
            if (C_id != delete_id || (C_userStatus == "admin") || (C_userStatus == "patient" && appointment_user_id == C_userID)) 
            {
                temp_data << line << endl;
            } else {
                found = true;
            }
        }

        main_data.close(); // Close the main file after reading
        temp_data.close(); // Close the temporary file after writing

        // Replace the main file with the temporary file
        remove("appointments.txt"); 
        rename("temp.txt", "appointments.txt"); 

        // Output result based on user type and deletion status
        if (found) 
        {
            // If the appointment is found, delete it
            cout << "Appointment " << delete_id << " deleted successfully." << endl;

            // Update the linked list
            try {
                int delete_id_int = stoi(delete_id); // Convert string to int safely
                Node* temp = main_node; 
                while (temp != nullptr) 
                {
                    if (temp->id == delete_id_int && 
                        ((C_userStatus == "admin") || 
                         (C_userStatus == "patient" && temp->user_id == C_userID)))
                    {
                        if (temp->prev) temp->prev->next = temp->next;
                        if (temp->next) temp->next->prev = temp->prev;
                        if (temp == main_node) main_node = temp->next;
                        delete temp;
                        break;
                    }
                    temp = temp->next; 
                }
            } catch (const std::exception& e) {
                cout << "Error: An unexpected error occurred while updating the appointment list." << endl;
            }
        } 
        else 
        {
            if (C_userStatus == "patient") 
            {
                // If the user is a patient, they can only delete their own appointments
                cout << "You can only delete your own appointments. Please check the appointment ID and try again." << endl;
            }
            else 
            {
                // If the user is a admin, and incorrect id is entered
                cout << "No appointment found with ID " << delete_id << ". Kindly check the ID and try again." << endl;
            }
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
        int searchID;
        cout << "Enter appointment ID to search: ";
        cin >> searchID;
        cin.ignore();

        // Check if the appointment list is empty
        if (!main_node)
        {
            cout << "No appointment found with ID " << searchID << ". Please review the ID and try again." ;
            return;
        }

        // Traverse the linked list to find the appointment
        Node *current = main_node;
        bool found = false;

        while (current != nullptr)
        {
            if (current->id == searchID)
            {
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
            cout << "Sorry~ No appointments found.\n." ;
        }
    }

    // Display all appointments or filter by username
    void Display()
    {
        cout << "Display Options:\n";
        cout << "1. Display all\n";
        cout << "2. Display by username\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        string username;
        if (choice == 2)
        {
            cout << "Enter username: ";
            getline(cin, username);
        }

        // Check if the appointment list is empty
        if (!main_node)
        {
            cout << "No appointment found with name " << username << ". Kindly review the name and try again.";
            return;
        }

        // Create vector to store appointments for sorting
        vector<Node *> appointments;
        Node *current = main_node;

        // Collect appointments based on user's choice
        while (current != nullptr)
        {
            if (choice == 1 || (choice == 2 && toLower(current->name) == toLower(username)))
            {
                appointments.push_back(current);
            }
            current = current->next;
        }

        if (appointments.empty())
        {
            cout << "Sorry~ No appointments found.\n";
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

        // Display header based on user's choice
        if (choice == 1)
        {
            cout << "\nBelow are the list of all appointments:" << endl;
        }
        else
        {
            cout << "\nAppointments found! Below are the list of appointments for " << username << ":" << endl;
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

}App;

// Authentication (id, username, password)
bool Auth () {
    fstream users_file;
    fstream user_file;
    
    users_file.open("users.txt", ios::out | ios::in | ios::app);
    user_file.open("current_user.txt", ios::out | ios::trunc);

    again1:
    again2:
    again3:

    int choice;
    string password, username, user_id;
    bool toggle = false;
    
    cout << "Do you wish to register or login" << endl;
    cout << "1) Login \n2) Register" << endl;
    cout << "\nYour Response: ";
    cin >> choice;
    cin.ignore();
    cout << endl;

    users_file.clear(); // Clear any error flags
    users_file.seekg(0); // Move the file pointer to the beginning

    if (choice == 1) // Login
    {
        // Prompt user for ID and password
        cout << "Please enter your ID: ";
        getline(cin, user_id);
        cout << "Please enter your password: ";
        getline(cin, password);
        cout << endl;

        string extract;
        queue <string> data;
        string check_id, check_password, status;
        // Read the users file to check credentials
        while (getline(users_file, extract)) {
            data = splitByComma(extract);

            check_id = data.front(); data.pop();
            username = data.front(); data.pop();
            check_password = data.front(); data.pop();
            status = data.front();
            // Check if the entered ID and password match any record
            if (user_id == check_id && password == check_password) 
            {
                user_file << check_id << "," << username << "," << status << endl;
                users_file.close();
                user_file.close();
                cout << "Authentication Successful!" << endl << endl;
                return true;
            }
        }
        // If no match found, prompt user to try again
        cout << "Wrong ID or password. Please try again." << endl << endl;
        goto again1;
    }
    else if (choice == 2) // Register
    {
        // Prompt user for ID, username, and password
        cout << "Please enter your ID: ";
        getline(cin, user_id);
        cout << "Please enter your username: ";
        getline(cin, username);
        cout << "Please enter your password: ";
        getline(cin, password);
        cout << endl;

        // Check if the ID or username already exists
        string extract;
        queue <string> data;
        string check_id, check_username, status;
        while (getline(users_file, extract)) {
            data = splitByComma(extract);

            check_id = data.front(); data.pop();
            check_username = data.front();
            
            if (user_id == check_id || username == check_username) 
            {
                toggle = true;
                break;
            }
        }

        // If ID or username is taken, prompt user to try again
        if (toggle == true) 
        {
            cout << "Your username or ID has been taken. Please try again." << endl << endl;
            goto again2;
        }
        else // If ID and username are available, proceed with registration
        {
            statusAgain:

            int choice = 1;
            int admin_count = 0;
            int max_admin = 2;
            string status;

            users_file.clear(); // Clear any error flags
            users_file.seekg(0); // Move the file pointer to the beginning

            string extract_admin; 
            queue <string> admin_data; // Queue to store admin data
            // Count the number of admins in the file
            while (getline(users_file, extract_admin)) 
            {
                admin_data = splitByComma(extract_admin);
                for (int i = 0; i < 3; i++) {
                    admin_data.pop();
                }
                if (admin_data.front() == "admin") {
                    ++admin_count;
                }
            }
            //if the number of admins is less than the maximum allowed, prompt user for status
            if (admin_count < max_admin) 
            {
                cout << "Are you a patient or an admin?\n1) Patient\n2) Admin" << endl;
                cout << "\nYour Response: ";
                cin >> choice;
                cout << endl;
            }
  
            // Set status based on user choice
            switch (choice) 
            {
                case 1:
                    status = "patient";
                    break;
                case 2:
                    status = "admin";
                    break;
                default:
                    cout << "Invalid input. Please try again." << endl << endl;
                    goto statusAgain;
            }

            users_file.clear();
            users_file.seekp(0, ios::end);
            users_file << user_id << "," << username << "," << password << "," << status << endl;
            user_file << user_id << "," << username << "," << status << endl;
            users_file.close();
            user_file.close();
            return true;
        }
    }
    else
    {
        cout << "Invalid input. Please try again." << endl << endl;
        goto again3;
    }

    users_file.close();
    user_file.close();
    return false;
}

// Prompt main user actions
int Prompt () {
    int choice;
    cout << "Please select one action: " << endl;
    cout << "1) Add appointment. \n2) Delete appointment. \n3) Edit appointment. \n4) Search appointment. \n5) Display appointment. \n6) Exit program." << endl;
    cout << "\nYour Response: ";
    cin >> choice;
    cin.ignore(); // Clear the newline character from the input buffer

    return choice;
}

// Evaluate choice
void Evaluation (int (*prompt_func)()) {
    int choice = prompt_func();

    switch (choice) {
        case 1: // Add appointment
            App.Add();
            break;
        case 2: // Delete appointment
            App.Delete();
            break;
        case 3: // Edit appointment
            App.Edit();
            break;
        case 4: // Search appointment
            App.Search();
            break;
        case 5: // Display all appointments
            App.Display();
            break;
        case 6: // Exit program
            cout << "\nThank you for using our appointment service. We are here to help whenever you need us!" << endl;
            exit(0); // <- Immediate termination
            break;
        default:
            cout << "Invalid input." << endl;
            break;
    }
}
 
int main () 
{
    char other_request;
    bool authentication = Auth();

    if (authentication == true) {
        // Let user to choose continue or exit the program
        do
        {
            Evaluation(&Prompt); // Pass the function pointer to Evaluation
            do
            {
                cout << "\nWould you like to perform another operation? (Y/N): ";
                cin >> other_request;
                cin.ignore(); // Clear the newline character./
                cout << "\n------------------------------------\n";

                if (other_request != 'Y' && other_request != 'y' && other_request != 'N' && other_request != 'n')
                {
                    cout << "\nInvalid input. Please enter Y or N." << endl;
                }
            }while (other_request != 'Y' && other_request != 'y' && other_request != 'N' && other_request != 'n');
            
        } while (other_request == 'Y' || other_request == 'y');
    
        if (other_request == 'N' || other_request == 'n')
        {
            cout << "Thank you for using our appointment service. We are here to help whenever you need us!" << endl;
        } 
    }

    system("pause"); // works only for Window
    return 0;
}
