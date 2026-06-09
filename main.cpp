#include <iostream>
#include <string>
#include <stack>
#include <queue>


using namespace std;

// Node class to represent each train record
class TrainNode {
public:
    int trainNumber;
    int availableTickets;
    string destination;
    string departureTime;
    TrainNode* next;

    // Constructor to initialize a train node
    TrainNode(int trainNumber, string destination, string departureTime, int availableTickets) {
        this->trainNumber = trainNumber;
        this->destination = destination;
        this->departureTime = departureTime;
        this->availableTickets = availableTickets;
        this->next = nullptr;
    }
};

// Class to manage the train records and ticket reservation system
class TrainTicketSystem {
private:
    TrainNode* head; // Head pointer of the linked list
    string passengers[100][2]; // Array to hold passenger username and password
    stack<int> passengerJourneyHistory[100]; // Array to hold journey history for each passenger
    int passengerCount = 0; // Count of passengers
    stack<int> adminJourneyHistory; // Stack to hold admin journey history
    queue<pair<string, pair<int, int>>> reservationRequests; // Queue to hold reservation requests (username, (train number, requested tickets))

    // Function to find the index of a passenger by username
    int findPassengerIndex(string username) {
        for (int i = 0; i < passengerCount; i++) {
            if (passengers[i][0] == username) {
                return i;
            }
        }
        return -1;
    }

public:
    // Constructor to initialize the TrainTicketSystem
    TrainTicketSystem() {
        head = nullptr;
    }

    // Function to add train record to the linked list
    void addTrain(int trainNumber, string destination, string departureTime, int availableTickets) {
        TrainNode* newTrain = new TrainNode(trainNumber, destination, departureTime, availableTickets);
        if (head == nullptr) {
            head = newTrain;
        } else {
            TrainNode* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newTrain;
        }
    }

    // Function to delete a train record from the linked list
    void deleteTrain(int trainNumber) {
        if (head == nullptr) {
            cout << "No trains available." << endl;
            return;
        }
        if (head->trainNumber == trainNumber) {
            TrainNode* temp = head;
            head = head->next;
            delete temp;
            cout << "Train deleted successfully." << endl;
            return;
        }
        TrainNode* temp = head;
        while (temp->next != nullptr && temp->next->trainNumber != trainNumber) {
            temp = temp->next;
        }
        if (temp->next == nullptr) {
            cout << "Train not found." << endl;
        } else {
            TrainNode* toDelete = temp->next;
            temp->next = temp->next->next;
            delete toDelete;
            cout << "Train deleted successfully." << endl;
        }
    }

    // Function to add passenger account
    void addPassengerAccount(string username, string password) {
        if (findPassengerIndex(username) != -1) {
            cout << "Username already exists. Please choose another username." << endl;
        } else {
            passengers[passengerCount][0] = username;
            passengers[passengerCount][1] = password;
            passengerCount++;
            cout << "Passenger account created successfully." << endl;
        }
    }

    // Function for passenger to reserve train ticket
    void reserveTicket(string username, int trainNumber, int requestedTickets) {
        TrainNode* temp = head;
        while (temp != nullptr) {
            if (temp->trainNumber == trainNumber) {
                if (temp->availableTickets >= requestedTickets) {
                    // Sufficient tickets available, reserve them
                    temp->availableTickets -= requestedTickets;
                    int passengerIndex = findPassengerIndex(username);
                    passengerJourneyHistory[passengerIndex].push(trainNumber); // Add to journey history
                    cout << "Tickets reserved successfully for Train Number " << trainNumber << endl;
                } else {
                    // Insufficient tickets, add request to the queue
                    reservationRequests.push(make_pair(username, make_pair(trainNumber, requestedTickets)));
                    cout << "Insufficient tickets available. Your request is added to the queue." << endl;
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Train with number " << trainNumber << " not found." << endl;
    }

    // Function to process reservation requests
    void processReservationRequests() {
        queue<pair<string, pair<int, int>>> remainingRequests;
        while (!reservationRequests.empty()) {
            string username = reservationRequests.front().first;
            int trainNumber = reservationRequests.front().second.first;
            int requestedTickets = reservationRequests.front().second.second;
            reservationRequests.pop();

            TrainNode* temp = head;
            while (temp != nullptr) {
                if (temp->trainNumber == trainNumber && temp->availableTickets >= requestedTickets) {
                    temp->availableTickets -= requestedTickets;
                    int passengerIndex = findPassengerIndex(username);
                    passengerJourneyHistory[passengerIndex].push(trainNumber); // Add to journey history
                    cout << "Processed reservation request for " << username << " on Train Number " << trainNumber << " with " << requestedTickets << " tickets." << endl;
                    break;
                }
                temp = temp->next;
            }
            if (temp == nullptr || temp->availableTickets < requestedTickets) {
                remainingRequests.push(make_pair(username, make_pair(trainNumber, requestedTickets)));
            }
        }
        swap(reservationRequests, remainingRequests);
    }

    // Function to display train details
    void showTrainDetails(int trainNumber) {
        TrainNode* temp = head;
        while (temp != nullptr) {
            if (temp->trainNumber == trainNumber) {
                cout << "Train Number: " << temp->trainNumber << endl;
                cout << "Destination: " << temp->destination << endl;
                cout << "Departure Time: " << temp->departureTime << endl;
                cout << "Available Tickets: " << temp->availableTickets << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Train with number " << trainNumber << " not found." << endl;
    }

    // Function to show all available trains report
    void showAvailableTrains() {
        TrainNode* temp = head;
        while (temp != nullptr) {
            cout << "Train Number: " << temp->trainNumber << endl;
            cout << "Destination: " << temp->destination << endl;
            cout << "Departure Time: " << temp->departureTime << endl;
            cout << "Available Tickets: " << temp->availableTickets << endl;
            cout << "--------------------------" << endl;
            temp = temp->next;
        }
    }

    // Function to show journey history for a passenger
    void showJourneyHistory(string username) {
        int passengerIndex = findPassengerIndex(username);

        if (passengerIndex == -1 || passengerJourneyHistory[passengerIndex].empty()) {
            cout << "No journey history for this user." << endl;
            return;
        }

        cout << "Journey History for " << username << ":" << endl;

        stack<int> tempStack;

        while (!passengerJourneyHistory[passengerIndex].empty()) {
            int trainNumber = passengerJourneyHistory[passengerIndex].top();
            showTrainDetails(trainNumber); // Display the details of the train
            tempStack.push(trainNumber);
            passengerJourneyHistory[passengerIndex].pop();
        }
        // Push the elements back onto the original stack
        while (!tempStack.empty()) {
            passengerJourneyHistory[passengerIndex].push(tempStack.top());
            tempStack.pop();
        }
    }

    // Function to cancel reserved ticket for a passenger
    void cancelTicket(string username, int trainNumber) {
        int passengerIndex = findPassengerIndex(username);
        if (passengerIndex == -1) {
            cout << "Passenger not found." << endl;
            return;
        }

        stack<int> tempStack;
        bool ticketFound = false;

        while (!passengerJourneyHistory[passengerIndex].empty()) {
            int currentTrainNumber = passengerJourneyHistory[passengerIndex].top();
            passengerJourneyHistory[passengerIndex].pop();
            if (currentTrainNumber == trainNumber && !ticketFound) {
                ticketFound = true;
                TrainNode* temp = head;
                while (temp != nullptr) {
                    if (temp->trainNumber == trainNumber) {
                        temp->availableTickets++; // Increment available tickets
                        break;
                    }
                    temp = temp->next;
                }

                cout << "Ticket for Train Number " << trainNumber << " canceled successfully." << endl;
            } else {
                tempStack.push(currentTrainNumber);
            }
        }
        // Restore the stack
        while (!tempStack.empty()) {
            passengerJourneyHistory[passengerIndex].push(tempStack.top());
            tempStack.pop();
        }

        if (!ticketFound) {
            cout << "Ticket for Train Number " << trainNumber << " not found in your journey history." << endl;
        }
    }

    // Function for passenger login
    bool loginPassenger(string username, string password) {
        int index = findPassengerIndex(username);
        if (index != -1 && passengers[index][1] == password) {
            cout << "Login successful. Welcome, " << username << "!" << endl;
            return true;
        } else {
            cout << "Invalid username or password." << endl;
            return false;
        }
    }

    // Function for admin login
    bool loginAdmin(string username, string password) {
        // Assuming a single admin with fixed credentials for simplicity
        if (username == "admin" && password == "adminpass") {
            cout << "Admin login successful. Welcome, admin!" << endl;
            return true;
        } else {
            cout << "Invalid admin credentials." << endl;
            return false;
        }
    }
};

int main() {
    TrainTicketSystem tts;

    // Adding some train records for demonstration
    tts.addTrain(101, "New York", "08:00 AM", 100);
    tts.addTrain(102, "Los Angeles", "09:00 AM", 50);
    tts.addTrain(103, "Chicago", "10:00 AM", 200);

    int choice;
    string username, password;
    int trainNumber, requestedTickets;
    string destination, departureTime;

    while (true) {
        cout << "\n===== Train Ticket Reservation System =====\n";
        cout << "1. Login as Passenger\n";
        cout << "2. Login as Admin\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;

                if (tts.loginPassenger(username, password)) {
                    int passengerChoice;
                    do {
                        cout << "\n=== Passenger Menu ===\n";
                        cout << "1. Reserve Ticket\n";
                        cout << "2. Show Available Trains\n";
                        cout << "3. Show Journey History\n";
                        cout << "4. Cancel Ticket\n";
                        cout << "5. Logout\n";
                        cout << "Enter your choice: ";
                        cin >> passengerChoice;

                        switch (passengerChoice) {
                            case 1:
                                cout << "Enter train number: ";
                                cin >> trainNumber;
                                cout << "Enter number of tickets: ";
                                cin >> requestedTickets;
                                tts.reserveTicket(username, trainNumber, requestedTickets);
                                break;
                            case 2:
                                tts.showAvailableTrains();
                                break;
                            case 3:
                                tts.showJourneyHistory(username);
                                break;
                            case 4:
                                cout << "Enter train number to cancel: ";
                                cin >> trainNumber;
                                tts.cancelTicket(username, trainNumber);
                                break;
                            case 5:
                                cout << "Logging out...\n";
                                break;
                            default:
                                cout << "Invalid choice. Please try again.\n";
                                break;
                        }
                    } while (passengerChoice != 5);
                }
                break;
            case 2:
                cout << "Enter admin username: ";
                cin >> username;
                cout << "Enter admin password: ";
                cin >> password;

                if (tts.loginAdmin(username, password)) {
                    int adminChoice;
                    do {
                        cout << "\n=== Admin Menu ===\n";
                        cout << "1. Add Train\n";
                        cout << "2. Delete Train\n";
                        cout << "3. Show Available Trains\n";
                        cout << "4. Process Reservation Requests\n";
                        cout << "5. Add Passenger Account\n";
                        cout << "6. Logout\n";
                        cout << "Enter your choice: ";
                        cin >> adminChoice;

                        switch (adminChoice) {
                            case 1:
                                cout << "Enter train number: ";
                                cin >> trainNumber;
                                cout << "Enter destination: ";
                                cin.ignore(); // To clear the newline character from input buffer
                                getline(cin, destination);
                                cout << "Enter departure time: ";
                                getline(cin, departureTime);
                                cout << "Enter available tickets: ";
                                cin >> requestedTickets;
                                tts.addTrain(trainNumber, destination, departureTime, requestedTickets);
                                break;
                            case 2:
                                cout << "Enter train number to delete: ";
                                cin >> trainNumber;
                                tts.deleteTrain(trainNumber);
                                break;
                            case 3:
                                tts.showAvailableTrains();
                                break;
                            case 4:
                                tts.processReservationRequests();
                                break;
                            case 5:
                                cout << "Enter username: ";
                                cin >> username;
                                cout << "Enter password: ";
                                cin >> password;
                                tts.addPassengerAccount(username, password);
                                break;
                            case 6:
                                cout << "Logging out...\n";
                                break;
                            default:
                                cout << "Invalid choice. Please try again.\n";
                                break;
                        }
                    } while (adminChoice != 6);
                }
                break;
            case 3:
                cout << "Exiting the system. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}
