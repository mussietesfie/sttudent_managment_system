// =====================================================
// Student Management System - STAGE 1 (Doubly Linked List)
// =====================================================

#include <iostream>   // cin, cout for input and output
#include <string>     // string type (allowed, it is not a container)
#include <limits>     // used to clear the cin buffer
using namespace std;

// ---------- 1. Student record ----------
struct Student {
    string id;          // unique student ID
    string name;        // full name
    string department;  // department
    int    year;        // year of study
    double gpa;         // GPA
};

// ---------- 2. Node: one student + next + prev ----------
struct Node {
    Student data;   // the student record
    Node*   next;   // points to the next node
    Node*   prev;   // points to the previous node

    // Constructor: a new node starts with next and prev set to nullptr
    Node(const Student& s) : data(s), next(nullptr), prev(nullptr) {}
};

// ---------- 3. Doubly linked list ----------
class StudentList {
private:
    Node* head;   // first node
    Node* tail;   // last node
    int   count;  // number of students

    // Helper: print one student
    void printStudent(const Student& s) const {
        cout << "ID: " << s.id
             << " | Name: " << s.name
             << " | Dept: " << s.department
             << " | Year: " << s.year
             << " | GPA: " << s.gpa << endl;
    }

public:
    StudentList() : head(nullptr), tail(nullptr), count(0) {}

    // Destructor: deletes every node when the program ends (no memory leak)
    ~StudentList() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nextNode = cur->next;  // save the next node first
            delete cur;                  // delete the current node
            cur = nextNode;              // move to the saved next node
        }
        head = tail = nullptr;
        count = 0;
    }

    // ---- 6. Search by ID (returns the node, or nullptr if not found) ----
    Node* search(const string& id) const {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data.id == id) return cur;  // found
            cur = cur->next;
        }
        return nullptr;  // not found
    }

    // ---- 1. Add at the beginning ----
    bool addAtBeginning(const Student& s) {
        if (search(s.id) != nullptr) {           // 10. reject duplicate ID
            cout << "Error: this ID already exists!" << endl;
            return false;
        }
        Node* n = new Node(s);                   // create the new node
        if (head == nullptr) {                   // empty list
            head = tail = n;
        } else {
            n->next = head;                      // new node points to old head
            head->prev = n;                      // old head points back to new node
            head = n;                            // new node becomes head
        }
        count++;
        return true;
    }

    // ---- 2. Add at the end ----
    bool addAtEnd(const Student& s) {
        if (search(s.id) != nullptr) {           // 10. reject duplicate ID
            cout << "Error: this ID already exists!" << endl;
            return false;
        }
        Node* n = new Node(s);
        if (tail == nullptr) {                   // empty list
            head = tail = n;
        } else {
            tail->next = n;                      // old tail points to new node
            n->prev = tail;                      // new node points back to old tail
            tail = n;                            // new node becomes tail
        }
        count++;
        return true;
    }

    // ---- 3. Insert at a position (positions start at 1) ----
    bool insertAtPosition(const Student& s, int pos) {
        if (pos < 1 || pos > count + 1) {        // invalid position
            cout << "Error: invalid position! (valid: 1 to " << count + 1 << ")" << endl;
            return false;
        }
        if (search(s.id) != nullptr) {           // 10. reject duplicate ID
            cout << "Error: this ID already exists!" << endl;
            return false;
        }
        if (pos == 1) return addAtBeginning(s);          // first position
        if (pos == count + 1) return addAtEnd(s);        // last position

        // Middle insertion: walk to the node currently at position pos
        Node* cur = head;
        for (int i = 1; i < pos; i++) cur = cur->next;

        Node* n = new Node(s);
        n->prev = cur->prev;       // new node points back to cur's previous node
        n->next = cur;             // new node points forward to cur
        cur->prev->next = n;       // cur's previous node points forward to new node
        cur->prev = n;             // cur points back to new node
        count++;
        return true;
    }

    // ---- 4. Display from head to tail ----
    void displayForward() const {
        if (head == nullptr) {
            cout << "The list is empty." << endl;
            return;
        }
        Node* cur = head;
        while (cur != nullptr) {
            printStudent(cur->data);
            cur = cur->next;           // move forward
        }
    }

    // ---- 5. Display from tail to head ----
    void displayBackward() const {
        if (tail == nullptr) {
            cout << "The list is empty." << endl;
            return;
        }
        Node* cur = tail;
        while (cur != nullptr) {
            printStudent(cur->data);
            cur = cur->prev;           // move backward
        }
    }

    // Show one student (used for search results)
    void showOne(Node* n) const {
        if (n != nullptr) printStudent(n->data);
    }

    // ---- 7. Update student information (the ID does not change) ----
    bool update(const string& id, const string& name, const string& dept,
                int year, double gpa) {
        Node* n = search(id);
        if (n == nullptr) {
            cout << "Error: this ID was not found!" << endl;
            return false;
        }
        n->data.name = name;
        n->data.department = dept;
        n->data.year = year;
        n->data.gpa = gpa;
        return true;
    }

    // ---- 8. Delete by ID ----
    bool deleteById(const string& id) {
        Node* n = search(id);
        if (n == nullptr) {
            cout << "Error: this ID was not found!" << endl;
            return false;
        }

        if (n == head && n == tail) {            // only node in the list
            head = tail = nullptr;
        } else if (n == head) {                  // first node
            head = head->next;
            head->prev = nullptr;
        } else if (n == tail) {                  // last node
            tail = tail->prev;
            tail->next = nullptr;
        } else {                                 // middle node
            n->prev->next = n->next;
            n->next->prev = n->prev;
        }
        delete n;                                // free the memory
        count--;
        return true;
    }

    // ---- 9. Count students ----
    int getCount() const { return count; }
};

// ---------- 4. Input helper functions ----------
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int readInt(const string& prompt, int minV, int maxV) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minV && x <= maxV) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid number! (" << minV << " to " << maxV << ")" << endl;
        cin.clear();                                              // clear the error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n');      // discard bad input
    }
}

double readGpa(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= 0.0 && x <= 4.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid GPA! (0.0 to 4.0)" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read a full student record from the user
Student readStudent() {
    Student s;
    s.id         = readLine("Student ID: ");
    s.name       = readLine("Full name: ");
    s.department = readLine("Department: ");
    s.year       = readInt("Year of study (1-7): ", 1, 7);
    s.gpa        = readGpa("GPA (0.0-4.0): ");
    return s;
}

// ---------- 5. Menu ----------
void showMenu() {
    cout << "\n========================================" << endl;
    cout << " STUDENT RECORD MANAGEMENT" << endl;
    cout << "========================================" << endl;
    cout << "1. Add at beginning" << endl;
    cout << "2. Add at end" << endl;
    cout << "3. Insert at position" << endl;
    cout << "4. Display head -> tail" << endl;
    cout << "5. Display tail -> head" << endl;
    cout << "6. Search by ID" << endl;
    cout << "7. Update student" << endl;
    cout << "8. Delete by ID" << endl;
    cout << "9. Count students" << endl;
    cout << "0. Exit" << endl;
    cout << "========================================" << endl;
}

int main() {
    StudentList list;
    int choice;

    do {
        showMenu();
        choice = readInt("Enter your choice: ", 0, 9);

        if (choice == 1) {
            Student s = readStudent();
            if (list.addAtBeginning(s)) cout << "Student added!" << endl;
        }
        else if (choice == 2) {
            Student s = readStudent();
            if (list.addAtEnd(s)) cout << "Student added!" << endl;
        }
        else if (choice == 3) {
            int pos = readInt("Position (starts at 1): ", 1, 1000000);
            Student s = readStudent();
            if (list.insertAtPosition(s, pos)) cout << "Student inserted!" << endl;
        }
        else if (choice == 4) {
            list.displayForward();
        }
        else if (choice == 5) {
            list.displayBackward();
        }
        else if (choice == 6) {
            string id = readLine("Enter ID to search: ");
            Node* n = list.search(id);
            if (n) list.showOne(n);
            else cout << "Student not found!" << endl;
        }
        else if (choice == 7) {
            string id = readLine("Enter ID of the student to update: ");
            if (list.search(id) == nullptr) {
                cout << "Error: this ID was not found!" << endl;
            } else {
                string name = readLine("New full name: ");
                string dept = readLine("New department: ");
                int year    = readInt("New year (1-7): ", 1, 7);
                double gpa  = readGpa("New GPA (0.0-4.0): ");
                if (list.update(id, name, dept, year, gpa))
                    cout << "Student updated!" << endl;
            }
        }
        else if (choice == 8) {
            string id = readLine("Enter ID of the student to delete: ");
            if (list.deleteById(id)) cout << "Student deleted!" << endl;
        }
        else if (choice == 9) {
            cout << "Total students: " << list.getCount() << endl;
        }
    } while (choice != 0);

    cout << "Goodbye!" << endl;
    return 0;   // the list destructor frees all memory automatically
}