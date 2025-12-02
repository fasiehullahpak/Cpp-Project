#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

// Node structure for linked list
struct Node {
    string name;
    string number;
    string email;
    Node* next;
};

// Stack structure for delete and update operations
struct StackNode {
    string name;
    string number;
    string email;
    StackNode* next;
};

// Main Class
class ContactManager {
private:
    Node* head; // Head of the linked list
    StackNode* top; // Top of the stack
public:
    ContactManager() {
        head = nullptr;
        top = nullptr;
    }

    // Function to add a new contact
    void addContact() {
        Node* newNode = new Node();
        cout << "Enter name: ";
        cin >> newNode->name;
        cout << "Enter number: ";
        cin >> newNode->number;
        cout << "Enter email: ";
        cin >> newNode->email;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        cout << "Contact added successfully!" << endl;
    }

    // Function to display all contacts
    void displayContacts() {
        if (head == nullptr) {
            cout << "No contacts available." << endl;
            return;
        }
        Node* temp = head;
        int i = 1;
        while (temp != nullptr) {
            cout << i << ". Name: " << temp->name << ", Number: " << temp->number << ", Email: " << temp->email << endl;
            temp = temp->next;
            i++;
        }
    }

    // Function to search for a contact
    void searchContact() {
        string query;
        cout << "Enter name or number to search: ";
        cin >> query;
        Node* temp = head;
        bool found = false;
        while (temp != nullptr) {
            if (temp->name == query || temp->number == query) {
                cout << "Name: " << temp->name << ", Number: " << temp->number << ", Email: " << temp->email << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "No matching contacts found." << endl;
        }
    }
  
    // Function to delete a contact
    void deleteContact() {
        displayContacts();
        string name;
        cout << "Enter the name of the contact to delete: ";
        cin >> name;
        Node* temp = head;
        Node* prev = nullptr;
        while (temp != nullptr) {
            if (temp->name == name) {
                // Push the contact to the stack for undo
                pushToStack(temp->name, temp->number, temp->email);
                if (prev == nullptr) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                delete temp;
                cout << "Contact deleted successfully!" << endl;
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "Contact not found." << endl;
    }

    // Function to update a contact
    void updateContact() {
        displayContacts();
        string name;
        cout << "Enter the name of the contact to update: ";
        cin >> name;
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->name == name) {
                // Push the contact to the stack for undo
                pushToStack(temp->name, temp->number, temp->email);
                cout << "Enter new name: ";
                cin >> temp->name;
                cout << "Enter new number: ";
                cin >> temp->number;
                cout << "Enter new email: ";
                cin >> temp->email;
                cout << "Contact updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Contact not found." << endl;
    }

    // Function to push a contact to the stack
    void pushToStack(string name, string number, string email) {
        StackNode* newNode = new StackNode();
        newNode->name = name;
        newNode->number = number;
        newNode->email = email;
        newNode->next = top;
        top = newNode;
    }

    // Function to save contacts to a file
    void saveContacts() {
        ofstream file("contacts.txt");
        Node* temp = head;
        while (temp != nullptr) {
            file << temp->name << "," << temp->number << "," << temp->email << endl;
            temp = temp->next;
        }
        file.close();
        cout << "Contacts saved successfully!" << endl;
    }

    // Function to load contacts from a file
    void loadContacts() {
        ifstream file("contacts.txt");
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string name, number, email;
            getline(ss, name, ',');
            getline(ss, number, ',');
            getline(ss, email);
            Node* newNode = new Node();
            newNode->name = name;
            newNode->number = number;
            newNode->email = email;
            newNode->next = nullptr;
            if (head == nullptr) {
                head = newNode;
            } else {
                Node* temp = head;
                while (temp->next != nullptr) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
        }
        file.close();
    }
};

int main() {
    ContactManager manager;
    manager.loadContacts();
    while (true) {
        cout << "\n1. Add Contact" << endl;
        cout << "2. Display Contacts" << endl;
        cout << "3. Search Contact" << endl;
        cout << "4. Delete Contact" << endl;
        cout << "5. Update Contact" << endl;
        cout << "6. Save Contacts" << endl;
        cout << "7. Exit" << endl;
        int choice;       
        cin >> choice;
        switch (choice) {
            case 1:
                manager.addContact();
                break;
            case 2:
                manager.displayContacts();
                break;
            case 3:
                manager.searchContact();
                break;
            case 4:
                manager.deleteContact();
                break;
            case 5:
                manager.updateContact();
                break;
            case 6:
                manager.saveContacts();
                break;
            case 7:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}