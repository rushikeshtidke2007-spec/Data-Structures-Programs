#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* insertNode(Node* root, int value) {
    if (!root) {
        Node* node = new Node{value, nullptr, nullptr};
        return node;
    }

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);

    return root;
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int value) {
    if (!root) return nullptr;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else {
        if (!root->left) {
            Node* right = root->right;
            delete root;
            return right;
        }
        if (!root->right) {
            Node* left = root->left;
            delete root;
            return left;
        }

        Node* minimum = findMin(root->right);
        root->data = minimum->data;
        root->right = deleteNode(root->right, minimum->data);
    }
    return root;
}

bool searchNode(Node* root, int value) {
    if (!root) return false;
    if (root->data == value) return true;
    if (value < root->data) return searchNode(root->left, value);
    return searchNode(root->right, value);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << ' ';
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->data << ' ';
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << ' ';
}

int treeDepth(Node* root) {
    if (!root) return 0;
    return 1 + max(treeDepth(root->left), treeDepth(root->right));
}

Node* copyTree(Node* root) {
    if (!root) return nullptr;
    return new Node{root->data, copyTree(root->left), copyTree(root->right)};
}

void mirrorTree(Node* root) {
    if (!root) return;
    swap(root->left, root->right);
    mirrorTree(root->left);
    mirrorTree(root->right);
}

void displayParentAndChildren(Node* root) {
    if (!root) return;
    if (root->left || root->right) {
        cout << "Parent " << root->data << ": ";
        if (root->left) cout << "Left " << root->left->data << ' ';
        if (root->right) cout << "Right " << root->right->data;
        cout << '\n';
    }
    displayParentAndChildren(root->left);
    displayParentAndChildren(root->right);
}

void displayLeafNodes(Node* root) {
    if (!root) return;
    if (!root->left && !root->right) cout << root->data << ' ';
    displayLeafNodes(root->left);
    displayLeafNodes(root->right);
}

void displayLevelWise(Node* root) {
    if (!root) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int size = q.size();
        while (size--) {
            Node* current = q.front();
            q.pop();
            cout << current->data << ' ';
            if (current->left) q.push(current->left);
            if (current->right) q.push(current->right);
        }
        cout << '\n';
    }
}

int main() {
    Node* root = nullptr;
    Node* copiedRoot = nullptr;
    int choice, value;

    do {
        cout << "\n1.Insert 2.Delete 3.Search 4.Inorder 5.Preorder "
                "6.Postorder\n";
        cout << "7.Depth 8.Mirror 9.Copy 10.Parent/Children "
                "11.Leaves 12.Level-wise 0.Exit\n";
        cin >> choice;

        if (choice == 1) {
            cout << "Value: ";
            cin >> value;
            root = insertNode(root, value);
        } else if (choice == 2) {
            cout << "Value: ";
            cin >> value;
            root = deleteNode(root, value);
        } else if (choice == 3) {
            cout << "Value: ";
            cin >> value;
            cout << (searchNode(root, value) ? "Found\n" : "Not found\n");
        } else if (choice == 4) {
            inorder(root);
            cout << '\n';
        } else if (choice == 5) {
            preorder(root);
            cout << '\n';
        } else if (choice == 6) {
            postorder(root);
            cout << '\n';
        } else if (choice == 7)
            cout << "Depth: " << treeDepth(root) << '\n';
        else if (choice == 8)
            mirrorTree(root);
        else if (choice == 9) {
            copiedRoot = copyTree(root);
            cout << "Copy inorder: ";
            inorder(copiedRoot);
            cout << '\n';
        } else if (choice == 10)
            displayParentAndChildren(root);
        else if (choice == 11) {
            displayLeafNodes(root);
            cout << '\n';
        } else if (choice == 12)
            displayLevelWise(root);
    } while (choice != 0);
}
