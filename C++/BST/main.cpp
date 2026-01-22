#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

bool czyBST2(Node* node, int min, int max) {
    if (node == nullptr) return true;
    if (node->data <= min || node->data >= max) return false;

    return czyBST2(node->left, min, node->data) &&
        czyBST2(node->right, node->data, max);
}

bool czyBST(Node* root) {
    return czyBST2(root, INT_MIN, INT_MAX);
}

Node* dodaj(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data)
        root->left = dodaj(root->left, value);
    else
        root->right = dodaj(root->right, value);
    return root;
}

Node* znajdzMin(Node* root) {
    while (root->left != nullptr) root = root->left;
    return root;
}

Node* usunNode(Node* root, int value) {
    if (root == nullptr) return root;
    if (value < root->data)
        root->left = usunNode(root->left, value);
    else if (value > root->data)
        root->right = usunNode(root->right, value);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = znajdzMin(root->right);
        root->data = temp->data;
        root->right = usunNode(root->right, temp->data);
    }
    return root;
}

bool znajdz(Node* root, int value) {
    if (root == nullptr) return false;
    if (root->data == value) return true;
    if (value < root->data)
        return znajdz(root->left, value);
    return znajdz(root->right, value);
}

int wysokosc(Node* root) {
    if (root == nullptr) return 0;
    int leftHeight = wysokosc(root->left);
    int rightHeight = wysokosc(root->right);
    return 1 + max(leftHeight, rightHeight);
}

int iloscNodeow(Node* root) {
    if (root == nullptr) return 0;
    return 1 + iloscNodeow(root->left) + iloscNodeow(root->right);
}

void odNajwiekszej(Node* root) {
    if (root == nullptr) return;
    odNajwiekszej(root->right);
    cout << root->data << " ";
    odNajwiekszej(root->left);
}

int main() {
    Node* root = nullptr;

    root = dodaj(root, 40);
    root = dodaj(root, 50);
    root = dodaj(root, 30);
    root = dodaj(root, 70);
    root = dodaj(root, 60);
    root = dodaj(root, 80);
    root = dodaj(root, 20);

    cout << "Czy drzewo jest BST? " << (czyBST(root) ? "Tak" : "Nie") << endl;
    cout << "Wysokosc drzewa: " << wysokosc(root) << endl;
    cout << "Liczba elementow: " << iloscNodeow(root) << endl;

    cout << "Elementy w kolejności malejacej: ";
    odNajwiekszej(root);
    cout << endl;

    cout << "Czy 60 znajduje sie w drzewie? " << (znajdz(root, 60) ? "Tak" : "Nie") << endl;

    root = usunNode(root, 60);
    cout << "Czy 60 znajduje sie w drzewie po usunieciu? " << (znajdz(root, 60) ? "Tak" : "Nie") << endl;
    cout << endl;

    return 0;
}
