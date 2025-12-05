#include <iostream>
using namespace std;

struct Ticket {
    string ticketID;
    string name;
    int age;
    string gender;
    string source;
    string destination;
    string busType;
    double fare;
    int seatNumber;
};

// BST Node
struct Node {
    Ticket data;
    Node* left;
    Node* right;

    Node(const Ticket& t) : data(t), left(nullptr), right(nullptr) {
        
    }
};

class BusReservationSystem {
private:
    Node* root;
    int ticketCounter;
    int seatCounter;

public:
    BusReservationSystem() {
        root = nullptr;
        ticketCounter = 1;
        seatCounter = 1;
    }

    // ============================
    // CITY FARE MENU
    // ============================
    double getFare(const string& src, const string& dst, const string& busType) {
        double baseFare = 0;

        // City pairs (you can add more)
        if ((src == "Lahore" && dst == "Islamabad") || (src == "Islamabad" && dst == "Lahore"))
            baseFare = 1500;
        else if ((src == "Lahore" && dst == "Karachi") || (src == "Karachi" && dst == "Lahore"))
            baseFare = 3500;
        else if ((src == "Islamabad" && dst == "Peshawar") || (src == "Peshawar" && dst == "Islamabad"))
            baseFare = 900;
        else
            baseFare = 1000; // default

        if (busType == "Luxury")
            baseFare *= 1.5;

        return baseFare;
    }

    // ============================
    // INSERT INTO BST
    // ============================
    Node* insert(Node* node, const Ticket& t) {
        if (node == nullptr) return new Node(t);

        if (t.ticketID < node->data.ticketID)
            node->left = insert(node->left, t);
        else
            node->right = insert(node->right, t);

        return node;
    }

    // ============================
    // BOOK TICKET
    // ============================
    void bookTicket() {
        Ticket t;

        cout << "\nEnter Passenger Name (one word): ";
        cin >> t.name;

        cout << "Enter Age: ";
        cin >> t.age;

        cout << "Enter Gender: ";
        cin >> t.gender;

        cout << "Enter Source (Lahore/Islamabad/Karachi/Peshawar): ";
        cin >> t.source;

        cout << "Enter Destination: ";
        cin >> t.destination;

        cout << "Enter Bus Type (Regular/Luxury): ";
        cin >> t.busType;

        t.ticketID = "T" + to_string(ticketCounter++);
        t.seatNumber = seatCounter++;
        t.fare = getFare(t.source, t.destination, t.busType);

        root = insert(root, t);

        cout << "\n✔ Ticket Booked Successfully!\n";
        displayTicket(t);
    }

    // ============================
    // INORDER TRAVERSAL (Sorted by Ticket ID)
    // ============================
    void inorder(Node* node, vector<Ticket>& list) {
        if (!node) return;
        inorder(node->left, list);
        list.push_back(node->data);
        inorder(node->right, list);
    }

    // ============================
    // VIEW ALL BOOKINGS
    // ============================
    void viewBookings() {
        if (!root) {
            cout << "\nNo bookings found.\n";
            return;
        }

        vector<Ticket> list;
        inorder(root, list);

        cout << "\n--- All Tickets (Sorted by Ticket ID) ---\n";
        for (auto& t : list) {
            displayTicket(t);
            cout << "------------------------\n";
        }
    }

    // ============================
    // SELECTION SORT (by NAME)
    // ============================
    void sortByName() {
        vector<Ticket> list;
        inorder(root, list);

        int n = list.size();
        for (int i = 0; i < n - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < n; j++) {
                if (list[j].name < list[minIndex].name)
                    minIndex = j;
            }
            swap(list[i], list[minIndex]);
        }

        cout << "\n--- Tickets Sorted by Passenger Name (Selection Sort) ---\n";
        for (auto& t : list) {
            displayTicket(t);
            cout << "------------------------\n";
        }
    }

    // ============================
    // DISPLAY SINGLE TICKET
    // ============================
    void displayTicket(const Ticket& t) {
        cout << "Ticket ID: " << t.ticketID << endl;
        cout << "Name: " << t.name << endl;
        cout << "Age: " << t.age << endl;
        cout << "Gender: " << t.gender << endl;
        cout << "Source: " << t.source << endl;
        cout << "Destination: " << t.destination << endl;
        cout << "Bus Type: " << t.busType << endl;
        cout << "Fare: Rs. " << t.fare << endl;
        cout << "Seat Number: " << t.seatNumber << endl;
    }

    // ============================
    // SEARCH TICKET BY ID
    // ============================
    Node* search(Node* node, const string& id) {
        if (!node) return nullptr;

        if (id == node->data.ticketID) return node;
        if (id < node->data.ticketID) return search(node->left, id);
        return search(node->right, id);
    }

    void findTicket() {
        string id;
        cout << "Enter Ticket ID: ";
        cin >> id;

        Node* result = search(root, id);
        if (!result)
            cout << "Ticket not found.\n";
        else
            displayTicket(result->data);
    }
};

int main() {
    BusReservationSystem system;
    int choice;

    do {
        cout << "\n--- Bus Reservation System ---\n";
        cout << "1. Book Ticket\n";
        cout << "2. View All Tickets\n";
        cout << "3. Search Ticket by ID\n";
        cout << "4. Sort Tickets by Name (Selection Sort)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: system.bookTicket(); break;
            case 2: system.viewBookings(); break;
            case 3: system.findTicket(); break;
            case 4: system.sortByName(); break;
            case 5: return 0;
            default: cout << "Invalid choice.\n";
        }

    } while (true);

    return 0;
}
