#include <iostream> 
#include <vector> 
#include <map> 
#include <string> 
#include <iomanip> 
 
using namespace std; 
 
// Room structure to store room details 
struct Room {     int roomNumber;     string type;     bool isOccupied; 
    double basePrice; 
 
    Room() : roomNumber(0), type(""), isOccupied(false), basePrice(0.0) {} 
    Room(int num, string t, double price)  
        : roomNumber(num), type(t), isOccupied(false), basePrice(price) {} }; 
 
// Resident class to store student details class Resident { public: 
    string id, name, phone;     int allocatedRoom; 
    double pendingBalance; 
 
    Resident(string id, string name, string phone, int room, double initialFee) {         this->id = id;         this->name = name;         this->phone = phone;         this->allocatedRoom = room; 
        this->pendingBalance = initialFee; 
    } 
 
    // Equivalent to Java's toString()     void display() const {         cout << "| " << left << setw(6) << id  
             << " | " << setw(12) << name  
             << " | Room: " << setw(3) << allocatedRoom  
             << " | Balance: $" << fixed << setprecision(2) << setw(8) << pendingBalance << " |" << endl; 
    } 
}; 
 
// Global variables (Static in Java Main) 
map<int, Room> rooms; 
vector<Resident> residents; 
 
// Helper to get available room numbers vector<int> getAvailableRooms() {     vector<int> available;     for (auto const& pair :rooms) {      	int num = pair.first;      	const Room& room = pair.second; 
        if (!room.isOccupied) { 
            available.push_back(num); 
        } 
    } 
    return available; 
} 
 
void initializeHostel() {     for (int i = 101; i <= 105; i++) rooms[i] = Room(i, "AC", 2000.0);     for (int i = 201; i <= 205; i++) rooms[i] = Room(i, "Non-AC", 1200.0); } 
 
void registerStudent() {     string name, id, phone;     cout << "Enter Student Name: "; getline(cin, name);     cout << "Enter Student ID: "; getline(cin, id);     cout << "Enter Phone Number: "; getline(cin, phone); 
 
    vector<int> available = getAvailableRooms();     cout << "Available Rooms: ";     for (int r : available) cout << r << " "; 
    cout << "\nSelect Room Number: "; 
     
    string roomInput;     getline(cin, roomInput); 
    int roomNum = stoi(roomInput); 
 
    if (rooms.count(roomNum) && !rooms[roomNum].isOccupied) { 
        rooms[roomNum].isOccupied = true;         residents.push_back(Resident(id, name, phone, roomNum, rooms[roomNum].basePrice));         cout << "Registration Successful for " << name << endl; 
    } else { 
        cout << "Registration Failed: Room unavailable or invalid." << endl; 
    } 
} 
 
void displayResidents() {     if (residents.empty()) {         cout << "No residents currently registered." << endl;         return; 
    } 
    cout << "\n--- Current Resident List ---" << endl;     for (const auto& r : residents) {         r.display(); 
    } 
} 
 
void handlePayment() { 
    string id;     cout << "Enter Student ID for Payment: "; getline(cin, id);     cout << "Enter Amount to Pay: ";     string amountInput;     getline(cin, amountInput);     double amount = stod(amountInput); 
 
    for (auto& r : residents) {         if (r.id == id) { // Simplified comparison             r.pendingBalance -= amount;             cout << "Transaction Recorded. New Balance: $" << fixed << setprecision(2) << r.pendingBalance << endl; 
            return; 
        } 
    } 
    cout << "Student ID not found." << endl; 
} 
 
int main() {     initializeHostel(); 
 
    cout << "==========================================" << endl;     cout << "      WELCOME TO HOSTEL MANAGEMENT       " << endl;     cout << "==========================================" << endl; 
 
    while (true) {         cout << "\n[1] Register Student\n [2] View Residents\n [3] Pay Fees\n [4] Exit" << endl;         cout << "Select Operation: "; 
         
        string input; 
        getline(cin, input); 
         try { 
            int choice = stoi(input);             switch (choice) {                 case 1: registerStudent(); break;                 case 2: displayResidents(); break;                 case 3: handlePayment(); break;                 case 4:  
                    cout << "Exiting System. Goodbye!" << endl;                     return 0;                 default:  
                    cout << "Invalid choice. Try again." << endl; 
            } 
        } catch (...) { 
            cout << "Error: Please enter a valid numeric input." << endl; 
        } 
    } 
    return 0; 
}?

