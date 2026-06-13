#include <iostream>
using namespace std;

struct NodeInt {
    int nomor;
    NodeInt* next;
};

struct NodeString {
    string nomor;
    NodeString* next;
};

int main() {
    NodeInt* node1 = new NodeInt();
    NodeString* node2 = new NodeString();

    node1->nomor = 10;
    node2->nomor = "Sepuluh";

    node1->next = node2;

    return 0;
}