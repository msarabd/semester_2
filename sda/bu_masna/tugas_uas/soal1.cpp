#include <iostream>
#include <cstdlib>
using namespace std;

struct node{
    int data;
    node* left, *right;

    node(int nilai){
        data = nilai;
        left = right = nullptr;
    }    
};

node* insert(node* root, int nilai){
    if (root == nullptr){
        return new node(nilai);
    }

    if (nilai < root->data){
        root->left = insert(root->left, nilai);
    } else if (nilai > root->data){
        root->right = insert(root->right, nilai);
    }

    return root;
} 

void preorder(node* root){
    if (root == nullptr){
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(node* root){
    if (root == nullptr){
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(node* root){
    if (root == nullptr){
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main(){
    int input;
    node* root = nullptr;
    
    system("cls");
    for (int i = 0; i < 11; i++){
        cout << "Masukkan data ke-" << i + 1 << ": ";
        cin >> input;

        root = insert(root, input);
    }

    cout << endl;
    cout << "Dengan preorder: "; preorder(root); cout << endl;
    cout << "Dengan inorder: "; inorder(root); cout << endl;
    cout << "Dengan postorder: "; postorder(root); cout << endl;
    
    cin.get();
    return 0;
}