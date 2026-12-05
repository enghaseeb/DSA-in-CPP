#include <iostream>
using namespace std;

class Node {
public:
    int key;
    float data;
    Node* lchild;
    Node* rchild;

    Node(int k, float d) {
        key = k;
        data = d;
        lchild = NULL;
        rchild = NULL;
    }
};

class bst {
private:
    Node* root;


    void inOrderHelper(Node* node) {
        if (node == NULL) return;
        inOrderHelper(node->lchild);
        cout << node->key << " ";
        inOrderHelper(node->rchild);
    }

    // Helper to free all heap memory when BST is destroyed
    void destroyTree(Node* node) {
        if (node == NULL) return;
        destroyTree(node->lchild);
        destroyTree(node->rchild);
        delete node;
    }

public:
    bst() {
        root = NULL;
    }

    ~bst() {
        destroyTree(root);
    }

    // Takes key and data to allocate safely on the heap
    void insertChild(int k, float d) {
        Node* n = new Node(k, d);
        if (root == NULL) {
            cout << n->key << " becomes the root" << endl;
            root = n;
            return;
        }

        Node* curr = root;
        Node* parent = NULL;

        while (curr != NULL) {
            parent = curr;
            if (n->key < curr->key) {
                curr = curr->lchild;
                if (curr == NULL) {
                    cout << "Moving to left -> " << n->key << " assigned to left of " << parent->key << endl;
                    parent->lchild = n;
                    return;
                }
            } else if (n->key > curr->key) {
                curr = curr->rchild;
                if (curr == NULL) {
                    cout << "Moving to right -> " << n->key << " assigned to right of " << parent->key << endl;
                    parent->rchild = n;
                    return;
                }
            } else {
                cout << "Duplicate key " << k << " ignored." << endl;
                delete n;
                return;
            }
        }
    }

    void searchByKey(int sk) {
        if (root == NULL) {
            cout << "The Tree is empty!" << endl;
            return;
        }

        Node* curr = root;
        while (curr != NULL) {
            if (curr->key == sk) {
                cout << "\n#######################################" << endl;
                cout << "Key " << sk << " is found! (Data: " << curr->data << ")" << endl;
                cout << "#######################################" << endl;
                return;
            }
            if (curr->key > sk) {
                curr = curr->lchild;
            } else {
                curr = curr->rchild;
            }
        }

        cout << "\n#######################################" << endl;
        cout << "The key " << sk << " is not found!" << endl;
        cout << "#######################################" << endl;
    }

    void lSearch() {
        if (root == NULL) {
            cout << "The Tree is empty!" << endl;
            return;
        }
        Node* curr = root;
        while (curr->lchild != NULL) {
            curr = curr->lchild;
        }
        cout << "\nThe left-most (minimum) key is " << curr->key << endl;
    }

    void rSearch() {
        if (root == NULL) {
            cout << "The Tree is empty!" << endl;
            return;
        }
        Node* curr = root;
        while (curr->rchild != NULL) {
            curr = curr->rchild;
        }
        cout << "The right-most (maximum) key is " << curr->key << endl;
    }

    
    bool deleteNode(int key) {
        if (root == NULL) {
            cout << "The tree is empty" << endl;
            return false;
        }

        Node* curr = root;
        Node* parent = NULL;
        bool isLeft = false;

        // 1. Find the node to delete and track its parent
        while (curr != NULL && curr->key != key) {
            parent = curr;
            if (key < curr->key) {
                isLeft = true;
                curr = curr->lchild;
            } else {
                isLeft = false;
                curr = curr->rchild;
            }
        }

        // Key not found
        if (curr == NULL) {
            cout << "Key " << key << " not found for deletion." << endl;
            return false;
        }

        // CASE 1: Node has NO children (Leaf node)
        if (curr->lchild == NULL && curr->rchild == NULL) {
            if (curr == root) {
                root = NULL;
            } else if (isLeft) {
                parent->lchild = NULL;
            } else {
                parent->rchild = NULL;
            }
            delete curr;
        }
        // CASE 2A: Node has ONLY a LEFT child
        else if (curr->rchild == NULL) {
            if (curr == root) {
                root = curr->lchild;
            } else if (isLeft) {
                parent->lchild = curr->lchild;
            } else {
                parent->rchild = curr->lchild;
            }
            delete curr;
        }
        // CASE 2B: Node has ONLY a RIGHT child
        else if (curr->lchild == NULL) {
            if (curr == root) {
                root = curr->rchild;
            } else if (isLeft) {
                parent->lchild = curr->rchild;
            } else {
                parent->rchild = curr->rchild;
            }
            delete curr;
        }
        // CASE 3: Node has BOTH left and right children
        else {
            // Find in-order successor (smallest node in right subtree)
            Node* sucParent = curr;
            Node* suc = curr->rchild;
            while (suc->lchild != NULL) {
                sucParent = suc;
                suc = suc->lchild;
            }

            // Copy successor's key and data into current node
            curr->key = suc->key;
            curr->data = suc->data;

            // Remove the successor node (which has at most a right child)
            if (sucParent == curr) {
                sucParent->rchild = suc->rchild;
            } else {
                sucParent->lchild = suc->rchild;
            }
            delete suc;
        }

        cout << "Successfully deleted key " << key << endl;
        return true;
    }

    void displayInOrder() {
        cout << "In-order traversal: ";
        inOrderHelper(root);
        cout << endl;
    }
};

int main() {
    bst b1;
    b1.insertChild(50, 4.5);
    b1.insertChild(30, 4.5);
    b1.insertChild(45, 4.5);
    b1.insertChild(47, 4.5);
    b1.insertChild(80, 4.5);
    b1.insertChild(20, 4.5);
    b1.insertChild(59, 4.5);
    b1.insertChild(4, 4.5);

    b1.displayInOrder();

    b1.searchByKey(45);
    b1.searchByKey(19);

    b1.lSearch();
    b1.rSearch();

    cout << "\n--- Deleting Root (50) ---" << endl;
    if (b1.deleteNode(50)) {
        cout << "Deletion done" << endl;
    } else {
        cout << "Deletion not done" << endl;
    }
    b1.displayInOrder();

    cout << "\n--- Deleting Non-Root Node with 2 Children (30) ---" << endl;
    b1.deleteNode(30);
    b1.displayInOrder();
    
    return 0;
}

