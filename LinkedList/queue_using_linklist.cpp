#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = NULL;
    }
};

class Queue {
private:
    Node* front; 
    Node* rear;  
public:
    Queue() {
        front = NULL;
        rear = NULL;
    }

    void enqueue(int val) {
        Node* newNode = new Node(val);
        if (rear == NULL) { 
            front = newNode;
            rear = newNode;
            cout << "Enqueued " << val << endl;
            return;
        }
        rear->next = newNode;
        rear = newNode;
        cout << "Enqueued " << val << endl;
    }

    
    void dequeue() {
        if (front == NULL) {
            cout << "Queue Underflow! Nothing to dequeue." << endl;
            return;
        }
        Node* temp = front;
        cout << "Dequeued " << front->data << " from the queue." << endl;
        front = front->next;

        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
    }

    
    void peekFront() {
        if (front == NULL) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Front element is: " << front->data << endl;
    }


    void display() {
        if (front == NULL) {
            cout << "Queue is empty." << endl;
            return;
        }
        Node* temp = front;
        cout << "Queue Elements (Front -> Rear): ";
        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    Queue q;
    int choice, val;
    do {
        cout << "\n--- QUEUE USING LINKED LIST ---" << endl;
        cout << "1. Enqueue\n2. Dequeue\n3. Peek Front\n4. Display Queue\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to enqueue: ";
                cin >> val;
                q.enqueue(val);
                break;
            case 2:
                q.dequeue();
                break;
            case 3:
                q.peekFront();
                break;
            case 4:
                q.display();
                break;
            case 0:
                cout << "Exiting Queue Program." << endl;
                break;
            default:
                cout << "Invalid Choice!" << endl;
        }
    } while (choice != 0);
    return 0;
}

