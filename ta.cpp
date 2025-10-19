#include <iostream>
using namespace std;

struct Node {
    int id;
    Node *left, *right;
};

Node* createNode(int id) {
    Node* node = new Node();
    node->id = id;
    node->left = node->right = NULL;
    return node;
}

Node* insertNode(Node* root, int id) {
    if (!root) return createNode(id);
    if (id < root->id) root->left = insertNode(root->left, id);
    else if (id > root->id) root->right = insertNode(root->right, id);
    return root;
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int id) {
    if (!root) return root;
    if (id < root->id) root->left = deleteNode(root->left, id);
    else if (id > root->id) root->right = deleteNode(root->right, id);
    else {
        if (!root->left) {
            Node* temp = root->right; delete root; return temp;
        }
        else if (!root->right) {
            Node* temp = root->left; delete root; return temp;
        }
        Node* temp = findMin(root->right);
        root->id = temp->id;
        root->right = deleteNode(root->right, temp->id);
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->id;
    if (root->right) cout << ", ";
    inorder(root->right);
}

bool searchNode(Node* root, int id) {
    if (!root) return false;
    if (id == root->id) return true;
    if (id < root->id) return searchNode(root->left, id);
    return searchNode(root->right, id);
}

int main() {
    Node* root = NULL;
    int pilihan, id;

    do {
        cout << "\n1. Tambah ID Buku\n2. Hapus ID Buku\n3. Cari ID Buku\n4. Tampilkan (Inorder)\n5. Keluar\nPilih: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "Masukkan ID: ";
            cin >> id;
            root = insertNode(root, id);
        }
        else if (pilihan == 2) {
            cout << "Masukkan ID yang dihapus: ";
            cin >> id;
            root = deleteNode(root, id);
        }
        else if (pilihan == 3) {
            cout << "Masukkan ID yang dicari: ";
            cin >> id;
            cout << (searchNode(root, id) ? "Ditemukan" : "Tidak ditemukan") << endl;
        }
        else if (pilihan == 4) {
            cout << "Inorder: ";
            inorder(root);
            cout << endl;
        }
    } while (pilihan != 5);

    return 0;
}
