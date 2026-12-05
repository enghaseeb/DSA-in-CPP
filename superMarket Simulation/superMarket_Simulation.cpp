#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// ==========================================
// PROBLEM 1: Linked-List Grocery & Queue Classes
// ==========================================

class GroceryItem {
public:
    string itemName;
    double price;
    GroceryItem* next;

    GroceryItem(string name, double itemPrice = 0.0)
        : itemName(name), price(itemPrice), next(nullptr) {}
};

class ItemList {
private:
    GroceryItem* head;
    int itemCount;

public:
    ItemList() : head(nullptr), itemCount(0) {}

    ~ItemList() {
        GroceryItem* curr = head;
        while (curr != nullptr) {
            GroceryItem* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    void addItem(const string& name, double price = 0.0) {
        GroceryItem* newItem = new GroceryItem(name, price);
        if (head == nullptr) {
            head = newItem;
        } else {
            GroceryItem* curr = head;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = newItem;
        }
        itemCount++;
    }

    int getItemCount() const {
        return itemCount;
    }

    void display() const {
        if (head == nullptr) {
            cout << "[No items]";
            return;
        }
        GroceryItem* curr = head;
        cout << "[";
        while (curr != nullptr) {
            cout << curr->itemName;
            if (curr->price > 0.0) {
                cout << " ($" << curr->price << ")";
            }
            if (curr->next != nullptr) {
                cout << ", ";
            }
            curr = curr->next;
        }
        cout << "]";
    }
};

// Forward declaration for JoinAQueue
class CustomerQueue;

class Customer {
public:
    int id;
    string name;
    ItemList* groceryList;

    Customer(int customerId, string customerName = "Guest")
        : id(customerId), name(customerName), groceryList(new ItemList()) {}

    ~Customer() {
        delete groceryList;
    }

    void addGrocery(const string& itemName, double price = 0.0) {
        groceryList->addItem(itemName, price);
    }

    int getGroceryCount() const {
        return groceryList->getItemCount();
    }

    void displayDetails() const {
        cout << "ID: " << id << " (" << name << ") - Items ("
             << groceryList->getItemCount() << "): ";
        groceryList->display();
    }

    // Problem 2: Strategy to choose which queue (0..numQueues-1) to join.
    // Picks the queue with the fewest customers; breaks ties by fewer total items,
    // then by lowest queue index.
    int JoinAQueue(CustomerQueue* queues, int numQueues);
};

struct QueueNode {
    Customer* customer;
    QueueNode* next;

    QueueNode(Customer* cust) : customer(cust), next(nullptr) {}
};

class CustomerQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;

public:
    CustomerQueue() : front(nullptr), rear(nullptr), size(0) {}

    ~CustomerQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    int getSize() const {
        return size;
    }

    int getTotalItems() const {
        int total = 0;
        QueueNode* curr = front;
        while (curr != nullptr) {
            if (curr->customer != nullptr) {
                total += curr->customer->getGroceryCount();
            }
            curr = curr->next;
        }
        return total;
    }

    void enqueue(Customer* cust) {
        QueueNode* newNode = new QueueNode(cust);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    Customer* dequeue() {
        if (isEmpty()) {
            return nullptr;
        }
        QueueNode* temp = front;
        Customer* removedCustomer = temp->customer;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        size--;
        return removedCustomer;
    }

    Customer* peekFront() const {
        return isEmpty() ? nullptr : front->customer;
    }

    // Displays all customers from first (front) to last (rear)
    void display() const {
        if (isEmpty()) {
            cout << "Empty";
            return;
        }
        QueueNode* curr = front;
        while (curr != nullptr) {
            if (curr->customer != nullptr) {
                cout << curr->customer->id << " (" << curr->customer->getGroceryCount() << " items)";
            }
            if (curr->next != nullptr) {
                cout << " -> ";
            }
            curr = curr->next;
        }
    }

    void displayDetailed(int queueNumber) const {
        cout << "Customer Queue " << queueNumber << ": ";
        display();
        cout << "\n";
        if (!isEmpty()) {
            QueueNode* curr = front;
            int pos = 1;
            while (curr != nullptr) {
                cout << "   " << pos++ << ". ";
                curr->customer->displayDetails();
                cout << "\n";
                curr = curr->next;
            }
        }
    }
};

int Customer::JoinAQueue(CustomerQueue* queues, int numQueues) {
    int chosenIndex = 0;
    for (int i = 1; i < numQueues; i++) {
        int currentCount = queues[i].getSize();
        int bestCount = queues[chosenIndex].getSize();

        if (currentCount < bestCount) {
            chosenIndex = i;
        } else if (currentCount == bestCount) {
            if (queues[i].getTotalItems() < queues[chosenIndex].getTotalItems()) {
                chosenIndex = i;
            }
        }
    }
    queues[chosenIndex].enqueue(this);
    return chosenIndex;
}

// ==========================================
// PROBLEM 2: Supermarket Checkout Simulation
// ==========================================

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printQueueStatus(CustomerQueue* queues, int numQueues, bool detailed = false) {
    cout << "\n--- Status of queues ---\n";
    for (int i = 0; i < numQueues; i++) {
        if (detailed) {
            queues[i].displayDetailed(i + 1);
        } else {
            cout << "Customer Queue " << (i + 1) << ": ";
            queues[i].display();
            cout << "\n";
        }
    }
    cout << "------------------------\n";
}

void addNewCustomer(CustomerQueue* queues, int numQueues) {
    int id = -1;
    while (true) {
        cout << "Please enter the customer ID (An integer from 1 to 100): ";
        if (cin >> id && id >= 1 && id <= 100) {
            clearInputBuffer();
            break;
        }
        cout << "Invalid ID. Please enter an integer between 1 and 100.\n";
        clearInputBuffer();
    }

    string name;
    cout << "Enter customer name (or press Enter for 'Customer_" << id << "'): ";
    getline(cin, name);
    if (name.empty()) {
        name = "Customer_" + to_string(id);
    }

    Customer* newCust = new Customer(id, name);

    int numItems = 0;
    while (true) {
        cout << "How many grocery items is " << name << " buying? ";
        if (cin >> numItems && numItems >= 0) {
            clearInputBuffer();
            break;
        }
        cout << "Please enter a non-negative integer.\n";
        clearInputBuffer();
    }

    for (int i = 0; i < numItems; i++) {
        string itemName;
        double price = 0.0;
        cout << "  Item " << (i + 1) << " name: ";
        getline(cin, itemName);
        if (itemName.empty()) {
            itemName = "Item_" + to_string(i + 1);
        }
        cout << "  Item " << (i + 1) << " price ($): ";
        if (!(cin >> price) || price < 0.0) {
            price = 0.0;
        }
        clearInputBuffer();
        newCust->addGrocery(itemName, price);
    }

    int qIndex = newCust->JoinAQueue(queues, numQueues);
    cout << "Customer in queue " << (qIndex + 1) << "\n";
}

void checkoutCustomer(CustomerQueue* queues, int numQueues) {
    cout << "\nSelect a queue to checkout front customer (1-" << numQueues
         << ", or 0 to simulate 1 minute passing across all queues): ";
    int choice = -1;
    if (!(cin >> choice)) {
        clearInputBuffer();
        cout << "Invalid selection.\n";
        return;
    }
    clearInputBuffer();

    if (choice == 0) {
        cout << "\n[Simulating 1 minute of checkout time...]\n";
        for (int i = 0; i < numQueues; i++) {
            if (!queues[i].isEmpty()) {
                Customer* frontCust = queues[i].peekFront();
                int items = frontCust->getGroceryCount();
                int processingTime = (items > 0 ? items : 1) + (rand() % 3); // 1 min/item + random 0..2 min
                cout << "Queue " << (i + 1) << " processing Customer ID " << frontCust->id
                     << " (est. " << processingTime << " min for " << items << " items)...\n";
                // Checkout customer after time step
                Customer* done = queues[i].dequeue();
                cout << "  -> Checked out and removed Customer ID " << done->id << " from Queue " << (i + 1) << ".\n";
                delete done;
            }
        }
        return;
    }

    if (choice < 1 || choice > numQueues) {
        cout << "Invalid queue number.\n";
        return;
    }

    CustomerQueue& targetQueue = queues[choice - 1];
    if (targetQueue.isEmpty()) {
        cout << "Customer Queue " << choice << " is already empty. No customer to checkout.\n";
        return;
    }

    Customer* frontCust = targetQueue.peekFront();
    int items = frontCust->getGroceryCount();
    int randomExtra = rand() % 4; // 0 to 3 extra minutes
    int checkoutMinutes = (items > 0 ? items : 1) + randomExtra;

    cout << "Checker at Queue " << choice << " took " << checkoutMinutes
         << " minute(s) to scan " << items << " item(s) for Customer ID " << frontCust->id << ".\n";

    Customer* checkedOut = targetQueue.dequeue();
    cout << "Customer ID " << checkedOut->id << " (" << checkedOut->name
         << ") checked out and removed from Queue " << choice << ".\n";
    delete checkedOut;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    const int NUM_QUEUES = 3;
    CustomerQueue queues[NUM_QUEUES];

    while (true) {
        cout << "\nPress 1 to add customer\n";
        cout << "Press 2 to checkout a customer\n";
        cout << "Press 3 to view detailed customer & grocery lists\n";
        cout << "Press 0 to exit\n";

        printQueueStatus(queues, NUM_QUEUES, false);

        cout << "Enter choice: ";
        int option;
        if (!(cin >> option)) {
            clearInputBuffer();
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        clearInputBuffer();

        switch (option) {
            case 1:
                addNewCustomer(queues, NUM_QUEUES);
                break;
            case 2:
                checkoutCustomer(queues, NUM_QUEUES);
                break;
            case 3:
                printQueueStatus(queues, NUM_QUEUES, true);
                break;
            case 0:
                cout << "Exiting supermarket simulation. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option. Please choose 1, 2, 3, or 0.\n";
                break;
        }
    }
}
