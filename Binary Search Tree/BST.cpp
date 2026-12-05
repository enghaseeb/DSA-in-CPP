#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* leftchild;
    Node* rightchild;

    Node(int value) {
        data = value;
        leftchild = nullptr;
        rightchild = nullptr;
    }
};

Node* createtree() {
    int data;

    cin >> data;

    if (data == -1) {
        return nullptr;
    }

    Node* root = new Node(data);

    cout << "Enter left child of " << data << " (-1 for no child): ";
    root->leftchild = createtree();

    cout << "Enter right child of " << data << " (-1 for no child): ";
    root->rightchild = createtree();

    return root;
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->leftchild);
    cout << root->data << " ";
    inorder(root->rightchild);
}

int main() {
    cout << "Enter root data (-1 for no node): ";

    Node* root = createtree();

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << endl;

    return 0;
}
