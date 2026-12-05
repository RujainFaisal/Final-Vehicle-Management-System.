//
//#include <iostream>
//#include <fstream>
//#include <string>
//#include <iomanip>
//using namespace std;
//
//const int MAX_VEHICLES = 100;
//
//struct Vehicle {
//    string make;
//    string model;
//    string name;
//    double price;
//};
//
//struct Client {
//    string clientName;
//    string contact;
//    Vehicle purchasedVehicle;
//};
//
//Vehicle inventory[MAX_VEHICLES];
//int vehicleCount = 0;
//
//// Save inventory to file
//void saveVehiclesToFile() {
//    ofstream outFile("vehicles.txt");
//    for (int i = 0; i < vehicleCount; i++) {
//        outFile << inventory[i].make << endl;
//        outFile << inventory[i].model << endl;
//        outFile << inventory[i].name << endl;
//        outFile << inventory[i].price << endl;
//    }
//    outFile.close();
//}
//
//// Load inventory from file
//void loadVehiclesFromFile() {
//    ifstream inFile("vehicles.txt");
//    while (inFile && vehicleCount < MAX_VEHICLES) {
//        Vehicle v;
//        getline(inFile, v.make);
//        getline(inFile, v.model);
//        getline(inFile, v.name);
//        inFile >> v.price;
//        inFile.ignore(); // skip newline after price
//
//        if (!v.make.empty() && !v.model.empty() && !v.name.empty())
//            inventory[vehicleCount++] = v;
//    }
//    inFile.close();
//}
//
//// Add a new vehicle
//void addVehicle() {
//    if (vehicleCount >= MAX_VEHICLES) {
//        cout << "Inventory is full.\n";
//        return;
//    }
//
//    Vehicle v;
//    cout << "Enter make: ";
//    cin >> v.make;
//    cout << "Enter model: ";
//    cin >> v.model;
//    cout << "Enter name: ";
//    cin >> v.name;
//    cout << "Enter price: ";
//    cin >> v.price;
//
//    inventory[vehicleCount++] = v;
//    saveVehiclesToFile();
//    cout << "Vehicle added.\n";
//}
//
//// View all vehicles
//void viewVehicles() {
//    if (vehicleCount == 0) {
//        cout << "No vehicles in inventory.\n";
//        return;
//    }
//
//    for (int i = 0; i < vehicleCount; i++) {
//        cout << "\nVehicle " << i + 1 << ":\n";
//        cout << "Make: " << inventory[i].make << endl;
//        cout << "Model: " << inventory[i].model << endl;
//        cout << "Name: " << inventory[i].name << endl;
//        cout << "Price: $" << fixed << setprecision(2) << inventory[i].price << endl;
//    }
//}
//
//// Search vehicle by make
//void searchVehicle() {
//    string make;
//    cout << "Enter make to search: ";
//    cin >> make;
//    bool found = false;
//
//    for (int i = 0; i < vehicleCount; i++) {
//        if (inventory[i].make == make) {
//            cout << "\nFound:\n";
//            cout << "Model: " << inventory[i].model << ", Name: " << inventory[i].name
//                 << ", Price: $" << fixed << setprecision(2) << inventory[i].price << endl;
//            found = true;
//        }
//    }
//
//    if (!found) {
//        cout << "No vehicles found for make: " << make << endl;
//    }
//}
//
//// Remove vehicle by number
//void removeVehicle() {
//    if (vehicleCount == 0) {
//        cout << "No vehicles to remove.\n";
//        return;
//    }
//
//    int num;
//    cout << "Enter vehicle number to remove (1 to " << vehicleCount << "): ";
//    cin >> num;
//
//    if (num < 1 || num > vehicleCount) {
//        cout << "Invalid number.\n";
//        return;
//    }
//
//    for (int i = num - 1; i < vehicleCount - 1; i++) {
//        inventory[i] = inventory[i + 1];
//    }
//
//    vehicleCount--;
//    saveVehiclesToFile();
//    cout << "Vehicle removed.\n";
//}
//
//// Sell a vehicle and record client details
//void sellVehicle() {
//    if (vehicleCount == 0) {
//        cout << "No vehicles to sell.\n";
//        return;
//    }
//
//    cout << "\nVehicles Available:\n";
//    for (int i = 0; i < vehicleCount; i++) {
//        cout << i + 1 << ". " << inventory[i].make << " " << inventory[i].model
//             << " - $" << fixed << setprecision(2) << inventory[i].price << endl;
//    }
//
//    int choice;
//    cout << "Enter the number of the vehicle being sold: ";
//    cin >> choice;
//
//    if (choice < 1 || choice > vehicleCount) {
//        cout << "Invalid selection.\n";
//        return;
//    }
//
//    Client buyer;
//    cin.ignore();  // Clear buffer
//    cout << "Enter client's full name: ";
//    getline(cin, buyer.clientName);
//    cout << "Enter client's contact number: ";
//    getline(cin, buyer.contact);
//
//    buyer.purchasedVehicle = inventory[choice - 1];
//
//    // Save to sales.txt
//    ofstream saleFile("sales.txt", ios::app);
//    if (saleFile.is_open()) {
//        saleFile << "Client Name: " << buyer.clientName << endl;
//        saleFile << "Contact: " << buyer.contact << endl;
//        saleFile << "Purchased: " << buyer.purchasedVehicle.make << " "
//                 << buyer.purchasedVehicle.model << " "
//                 << buyer.purchasedVehicle.name << endl;
//        saleFile << "Price: $" << fixed << setprecision(2)
//                 << buyer.purchasedVehicle.price << endl;
//        saleFile << "-----------------------------\n";
//        saleFile.close();
//    }
//
//    // Remove vehicle from inventory
//    for (int i = choice - 1; i < vehicleCount - 1; i++) {
//        inventory[i] = inventory[i + 1];
//    }
//    vehicleCount--;
//    saveVehiclesToFile();
//
//    cout << "Vehicle sold and client details saved.\n";
//    cout << "--------------------------------------\n";
//}
//
//// View all client records from sales.txt
//void viewClientRecords() {
//    ifstream saleFile("sales.txt");
//    if (!saleFile.is_open()) {
//        cout << "No client records found.\n";
//        return;
//    }
//
//    cout << "\n===== Client Purchase Records =====\n";
//    string line;
//    while (getline(saleFile, line)) {
//        cout << line << endl;
//    }
//    saleFile.close();
//}
//
//// Menu display
//void showMenu() {
//    cout << "\n===== Automotive Management System =====\n";
//    cout << "1. Add Vehicle\n";
//    cout << "2. View Vehicles\n";
//    cout << "3. Search Vehicle by Make\n";
//    cout << "4. Remove Vehicle\n";
//    cout << "5. Sell Vehicle\n";
//    cout << "6. View Client Records\n";
//    cout << "7. Exit\n";
//    cout << "Choose an option: ";
//}
//
//// Main function
//int main() {
//    loadVehiclesFromFile();
//    int choice;
//
//    do {
//        showMenu();
//        cin >> choice;
//
//        switch (choice) {
//            case 1: addVehicle(); break;
//            case 2: viewVehicles(); break;
//            case 3: searchVehicle(); break;
//            case 4: removeVehicle(); break;
//            case 5: sellVehicle(); break;
//            case 6: viewClientRecords(); break;
//            case 7: cout << "Goodbye!\n"; break;
//            default: cout << "Invalid option.\n";
//        }
//
//    } while (choice != 7);
//
//    return 0;
//}
//
//



#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_VEHICLES = 100;

struct Vehicle {
    string make;
    string model;
    string name;
    double price;
};

struct Client {
    string clientName;
    string contact;
    Vehicle purchasedVehicle;
};

Vehicle inventory[MAX_VEHICLES];
int vehicleCount = 0;

// Save inventory to file
void saveVehiclesToFile() {
    ofstream outFile("vehicles.txt");
    if (!outFile) {
        cout << "Error saving vehicle data.\n";
        return;
    }
    for (int i = 0; i < vehicleCount; i++) {
        outFile << inventory[i].make << endl;
        outFile << inventory[i].model << endl;
        outFile << inventory[i].name << endl;
        outFile << inventory[i].price << endl;
    }
    outFile.close();
}

// Load inventory from file
void loadVehiclesFromFile() {
    ifstream inFile("vehicles.txt");
    if (!inFile) {
        cout << "No vehicle data found.\n";
        return;
    }

    while (vehicleCount < MAX_VEHICLES && getline(inFile, inventory[vehicleCount].make)) {
        getline(inFile, inventory[vehicleCount].model);
        getline(inFile, inventory[vehicleCount].name);
        inFile >> inventory[vehicleCount].price;
        inFile.ignore();  // consume the newline
        vehicleCount++;
    }

    inFile.close();
}

// Add a new vehicle
void addVehicle() {
    if (vehicleCount >= MAX_VEHICLES) {
        cout << "Inventory is full.\n";
        return;
    }

    Vehicle v;
    cin.ignore();  // clear buffer before getline
    cout << "Enter make: ";
    getline(cin, v.make);
    cout << "Enter model: ";
    getline(cin, v.model);
    cout << "Enter name: ";
    getline(cin, v.name);
    cout << "Enter price: ";
    cin >> v.price;

    inventory[vehicleCount++] = v;
    saveVehiclesToFile();
    cout << "Vehicle added successfully.\n";
}

// View all vehicles
void viewVehicles() {
    if (vehicleCount == 0) {
        cout << "No vehicles in inventory.\n";
        return;
    }

    for (int i = 0; i < vehicleCount; i++) {
        cout << "\nVehicle " << i + 1 << ":\n";
        cout << "Make: " << inventory[i].make << endl;
        cout << "Model: " << inventory[i].model << endl;
        cout << "Name: " << inventory[i].name << endl;
        cout << "Price: $" << fixed << setprecision(2) << inventory[i].price << endl;
    }
}

// Search vehicle by make
void searchVehicle() {
    string make;
    cin.ignore();
    cout << "Enter make to search: ";
    getline(cin, make);
    bool found = false;

    for (int i = 0; i < vehicleCount; i++) {
        if (inventory[i].make == make) {
            cout << "\nFound:\n";
            cout << "Model: " << inventory[i].model << ", Name: " << inventory[i].name
                 << ", Price: $" << fixed << setprecision(2) << inventory[i].price << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No vehicles found for make: " << make << endl;
    }
}

// Remove vehicle by number
void removeVehicle() {
    if (vehicleCount == 0) {
        cout << "No vehicles to remove.\n";
        return;
    }

    int num;
    cout << "Enter vehicle number to remove (1 to " << vehicleCount << "): ";
    cin >> num;

    if (num < 1 || num > vehicleCount) {
        cout << "Invalid number.\n";
        return;
    }

    for (int i = num - 1; i < vehicleCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    vehicleCount--;
    saveVehiclesToFile();
    cout << "Vehicle removed.\n";
}

// Sell a vehicle and record client details
void sellVehicle() {
    if (vehicleCount == 0) {
        cout << "No vehicles to sell.\n";
        return;
    }

    cout << "\nVehicles Available:\n";
    for (int i = 0; i < vehicleCount; i++) {
        cout << i + 1 << ". " << inventory[i].make << " " << inventory[i].model
             << " - $" << fixed << setprecision(2) << inventory[i].price << endl;
    }

    int choice;
    cout << "Enter the number of the vehicle being sold: ";
    cin >> choice;

    if (choice < 1 || choice > vehicleCount) {
        cout << "Invalid selection.\n";
        return;
    }

    Client buyer;
    cin.ignore();  // Clear buffer
    cout << "Enter client's full name: ";
    getline(cin, buyer.clientName);
    cout << "Enter client's contact number: ";
    getline(cin, buyer.contact);

    buyer.purchasedVehicle = inventory[choice - 1];

    ofstream saleFile("sales.txt", ios::app);
    if (saleFile.is_open()) {
        saleFile << "Client Name: " << buyer.clientName << endl;
        saleFile << "Contact: " << buyer.contact << endl;
        saleFile << "Purchased: " << buyer.purchasedVehicle.make << " "
                 << buyer.purchasedVehicle.model << " "
                 << buyer.purchasedVehicle.name << endl;
        saleFile << "Price: $" << fixed << setprecision(2)
                 << buyer.purchasedVehicle.price << endl;
        saleFile << "-----------------------------\n";
        saleFile.close();
    } else {
        cout << "Error saving client data.\n";
    }

    for (int i = choice - 1; i < vehicleCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    vehicleCount--;
    saveVehiclesToFile();
    cout << "Vehicle sold and client details saved.\n";
}

// View all client records from sales.txt
void viewClientRecords() {
    ifstream saleFile("sales.txt");
    if (!saleFile.is_open()) {
        cout << "No client records found.\n";
        return;
    }

    cout << "\n===== Client Purchase Records =====\n";
    string line;
    while (getline(saleFile, line)) {
        cout << line << endl;
    }
    saleFile.close();
}

// Menu display
void showMenu() {
    cout << "\n===== Automotive Management System =====\n";
    cout << "1. Add Vehicle\n";
    cout << "2. View Vehicles\n";
    cout << "3. Search Vehicle by Make\n";
    cout << "4. Remove Vehicle\n";
    cout << "5. Sell Vehicle\n";
    cout << "6. View Client Records\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

// Main function
int main() {
    loadVehiclesFromFile();
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: addVehicle(); break;
            case 2: viewVehicles(); break;
            case 3: searchVehicle(); break;
            case 4: removeVehicle(); break;
            case 5: sellVehicle(); break;
            case 6: viewClientRecords(); break;
            case 7: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option.\n";
        }

    } while (choice != 7);

    return 0;
}
