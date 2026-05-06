#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// ---  DATA STRUCTURE (Linear Linked List) ---
// Кожна компонента містить термін і від 1 до 5 рядків пояснення
struct HelpEntry {
    string term;
    vector<string> definitions;
};

struct Node {
    HelpEntry data;
    Node* next;
};

// --- INPUT CONTROL FUNCTIONS (Set/Input phase) ---

// Функція контролю помилок при введенні чисел
int getValidatedInt(string message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Error: Please enter a valid integer number." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Функція для зчитування рядків 
string getLineFromKeyboard(string message) {
    string temp;
    cout << message;
    getline(cin, temp);
    return temp;
}

// --- LIST OPERATIONS (Standard Actions) ---
// Функція, яка створює новий елемент (Return-only logic)
HelpEntry createNewHelpEntry() {
    HelpEntry entry;
    entry.term = getLineFromKeyboard("Enter term name: ");

    int lines = getValidatedInt("How many lines of explanation? (1-5): ");
    if (lines < 1) lines = 1;
    if (lines > 5) lines = 5;

    for (int i = 0; i < lines; ++i) {
        entry.definitions.push_back(getLineFromKeyboard("Line " + to_string(i + 1) + ": "));
    }
    return entry;
}

void addToList(Node*& head, HelpEntry entry) {
    Node* newNode = new Node{ entry, nullptr };
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
}

// Функція вилучення за терміном
bool removeByTerm(Node*& head, string target) {
    Node* current = head;
    Node* prev = nullptr;

    while (current) {
        if (current->data.term == target) {
            if (prev) prev->next = current->next;
            else head = current->next;
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// Функція, яка шукає термін (Повертає вказівник або nullptr)
HelpEntry* searchHelpTerm(Node* head, string target) {
    Node* current = head;
    while (current) {
        if (current->data.term == target) return &(current->data);
        current = current->next;
    }
    return nullptr;
}

// Сортування списку за алфавітом (Bubble Sort)
void sortHelpList(Node*& head) {
    if (!head || !head->next) return;
    bool swapped;
    do {
        swapped = false;
        Node* curr = head;
        while (curr->next) {
            if (curr->data.term > curr->next->data.term) {
                swap(curr->data, curr->next->data);
                swapped = true;
            }
            curr = curr->next;
        }
    } while (swapped);
}

// ---  FILE OPERATIONS (Save/Load) ---

void saveToFile(Node* head) {
    string filename = getLineFromKeyboard("Enter filename to save (e.g., data.txt): ");
    ofstream out(filename);
    if (!out) {
        cout << "File error!" << endl;
        return;
    }
    Node* curr = head;
    while (curr) {
        out << curr->data.term << "\n" << curr->data.definitions.size() << "\n";
        for (const string& line : curr->data.definitions) out << line << "\n";
        curr = curr->next;
    }
    out.close();
    cout << "Structure saved to " << filename << endl;
}

void loadFromFile(Node*& head) {
    string filename = getLineFromKeyboard("Enter filename to load: ");
    ifstream in(filename);
    if (!in) {
        cout << "File not found!" << endl;
        return;
    }
    // Clear current list
    while (head) { Node* t = head; head = head->next; delete t; }

    string term;
    while (getline(in, term)) {
        HelpEntry e; e.term = term;
        int lines; in >> lines; in.ignore();
        for (int i = 0; i < lines; i++) {
            string line; getline(in, line);
            e.definitions.push_back(line);
        }
        addToList(head, e);
    }
    cout << "Data loaded successfully." << endl;
}

// ---  OUTPUT FUNCTIONS (Init/View phase) ---

// [Action: View list]
void displayFullHelp(Node* head) {
    if (!head) {
        cout << "The help system is empty." << endl;
        return;
    }
    cout << "\n--- FULL HELP CONTENT ---" << endl;
    Node* curr = head;
    while (curr) {
        cout << "[" << curr->data.term << "]" << endl;
        for (const string& s : curr->data.definitions) cout << "   > " << s << endl;
        curr = curr->next;
    }
}

// ---  MAIN INTERFACE (Menu) ---

int main() {
    Node* head = nullptr;
    int choice;

    do {
        cout << "\n1. Add Term | 2. View All | 3. Search | 4. Delete | 5. Sort | 6. Save | 7. Load | 0. Exit" << endl;
        choice = getValidatedInt("Choice: ");

        switch (choice) {
        case 1:
            addToList(head, createNewHelpEntry());
            break;
        case 2:
            displayFullHelp(head);
            break;
        case 3: {
            string key = getLineFromKeyboard("Search for: ");
            HelpEntry* res = searchHelpTerm(head, key);
            if (res) {
                for (const string& s : res->definitions) cout << "Result: " << s << endl;
            }
            else cout << "Not found." << endl;
            break;
        }
        case 4: {
            string key = getLineFromKeyboard("Delete term: ");
            if (removeByTerm(head, key)) cout << "Success." << endl;
            else cout << "Not found." << endl;
            break;
        }
        case 5:
            sortHelpList(head);
            cout << "List sorted." << endl;
            break;
        case 6: saveToFile(head); break;
        case 7: loadFromFile(head); break;
        }
    } while (choice != 0);

    return 0;
}