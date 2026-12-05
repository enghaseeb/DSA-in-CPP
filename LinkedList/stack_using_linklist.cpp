#include <iostream>
using namespace::std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = NULL;
    }
};

class Stack {
private:
    Node* top; 
public:
    Stack() {
        top = NULL;
    }

    
    void push(int val) {
        Node* newNode = new Node(val);
        newNode->next = top;
        top = newNode;
        cout << "Pushed " << val << " onto the stack." << endl;
    }

    
    void pop() {
        if (top == NULL) {
            cout << "Stack Underflow! Nothing to pop." << endl;
            return;
        }
        Node* temp = top;
        cout << "Popped " << top->data << " from the stack." << endl;
        top = top->next;
        delete temp;
    }

    
    void peek() {
        if (top == NULL) {
            cout << "Stack is empty." << endl;
            return;
        }
        cout << "Top element is: " << top->data << endl;
    }

    
    void display() {
        if (top == NULL) {
            cout << "Stack is empty." << endl;
            return;
        }
        Node* temp = top;
        cout << "Stack Elements (Top -> Bottom): ";
        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    Stack s;
    int choice, val;
    do {
        cout << "\n--- STACK USING LINKED LIST ---" << endl;
        cout << "1. Push\n2. Pop\n3. Peek\n4. Display Stack\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to push: ";
                cin >> val;
                s.push(val);
                break;
            case 2:
                s.pop();
                break;
            case 3:
                s.peek();
                break;
            case 4:
                s.display();
                break;
            case 0:
                cout << "Exiting Stack Program." << endl;
                break;
            default:
                cout << "Invalid Choice!" << endl;
        }
    } while (choice != 0);
    return 0;
}

