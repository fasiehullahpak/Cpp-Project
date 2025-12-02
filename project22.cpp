#include <iostream>
#include <fstream>
using namespace std;

//==============================//
//      CONTACT STRUCTURE       //
//==============================//

struct Contact {
    string name;
    string number;
    string email;
};

//==============================//
//         STACK FOR UNDO       //
//==============================//

struct StackNode {
    Contact data;
    StackNode* next;
};

StackNode* topNode = nullptr;

void push(Contact c) {
    StackNode* newNode = new StackNode();
    newNode->data = c;
    newNode->next = topNode;
    topNode = newNode;
}

bool isStackEmpty() {
    return topNode == nullptr;
}

Contact pop() {
    if (isStackEmpty()) return {"", "", ""};
    StackNode* temp = topNode;
    Contact c = temp->data;
    topNode = topNode->next;
    delete temp;
    return c;
}

//==============================//
//     LINKED LIST FOR SEARCH   //
//==============================//

struct Node {
    Contact data;
    Node* next;
};

Node* head = nullptr;

// Insert into linked list for search
void insertIntoLinkedList(Contact c) {
    Node* newNode = new Node();
    newNode->data = c;
    newNode->next = head;
    head = newNode;
}

// Search contact
void searchContact() {
    string query;
    cout << "Enter name or number to search: ";
    cin >> query;

    Node* temp = head;
    bool found = false;

    while (temp != nullptr) {
        if (temp->data.name == query || temp->data.number == query) {
            cout << "\nContact Found:\n";
            cout << "Name   : " << temp->data.name << endl;
            cout << "Number : " << temp->data.number << endl;
            cout << "Email  : " << temp->data.email << endl;
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (!found) cout << "\nContact Not Found!\n";
}

//==============================//
//      ARRAY FOR CONTACTS      //
//==============================//

Contact contactArray[100];
int totalContacts = 0;

// Add new contact
void addContact() {
    Contact c;

    cout << "\nEnter Name: ";
    cin >> c.name;
    cout << "Enter Number: ";
    cin >> c.number;
    cout << "Enter Email: ";
    cin >> c.email;

    contactArray[totalContacts++] = c;

    insertIntoLinkedList(c); // also save in linked list

    cout << "\nContact Added Successfully!\n";
}

// Display all contacts
void displayContacts() {
    if (totalContacts == 0) {
        cout << "\nNo Contacts Available!\n";
        return;
    }

    cout << "\n===== CONTACT LIST =====\n";
    for (int i = 0; i < totalContacts; i++) {
        cout << i + 1 << ". " << contactArray[i].name
             << " - " << contactArray[i].number
             << " - " << contactArray[i].email << endl;
    }
}

//==============================//
//      UPDATE A CONTACT        //
//==============================//

void updateContact() {
    displayContacts();
    if (totalContacts == 0) return;

    int index;
    cout << "\nEnter contact number to update: ";
    cin >> index;

    if (index < 1 || index > totalContacts) {
        cout << "Invalid index!\n";
        return;
    }

    index--; // convert to 0-based index

    // Push old data to stack
    push(contactArray[index]);

    cout << "\nEnter New Name: ";
    cin >> contactArray[index].name;

    cout << "Enter New Number: ";
    cin >> contactArray[index].number;

    cout << "Enter New Email: ";
    cin >> contactArray[index].email;

    cout << "\nContact Updated Successfully!\n";
}

//==============================//
//      DELETE A CONTACT        //
//==============================//

void deleteContact() {
    displayContacts();
    if (totalContacts == 0) return;

    int index;
    cout << "\nEnter contact index to delete: ";
    cin >> index;

    if (index < 1 || index > totalContacts) {
        cout << "Invalid index!\n";
        return;
    }

    index--;

    // Save deleted contact in stack
    push(contactArray[index]);

    // Shift array
    for (int i = index; i < totalContacts - 1; i++) {
        contactArray[i] = contactArray[i + 1];
    }

    totalContacts--;

    cout << "\nContact Deleted Successfully!\n";
}

//==============================//
//     SAVE CONTACTS TO FILE    //
//==============================//

void saveContacts() {
    ofstream file("contacts.txt");

    for (int i = 0; i < totalContacts; i++) {
        file << contactArray[i].name << " "
             << contactArray[i].number << " "
             << contactArray[i].email << endl;
    }

    file.close();
    cout << "\nContacts Saved Successfully!\n";
}

//==============================//
//     LOAD CONTACTS FROM FILE  //
//==============================//

void loadContacts() {
    ifstream file("contacts.txt");

    totalContacts = 0;

    while (file >> contactArray[totalContacts].name
                >> contactArray[totalContacts].number
                >> contactArray[totalContacts].email) 
    {
        insertIntoLinkedList(contactArray[totalContacts]);
        totalContacts++;
    }

    file.close();
    cout << "\nContacts Loaded Successfully!\n";
}

//==============================//
//            MAIN MENU         //
//==============================//

int main() {
    int choice;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Update Contact\n";
        cout << "3. Delete Contact\n";
        cout << "4. Search Contact\n";
        cout << "5. Display Contacts\n";
        cout << "6. Save Contacts\n";
        cout << "7. Load Contacts\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addContact(); break;
        case 2: updateContact(); break;
        case 3: deleteContact(); break;
        case 4: searchContact(); break;
        case 5: displayContacts(); break;
        case 6: saveContacts(); break;
        case 7: loadContacts(); break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
