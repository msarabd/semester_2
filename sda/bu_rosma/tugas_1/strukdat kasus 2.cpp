#include <iostream>
using namespace std;

struct NodeA {
    int f1;
    int f2;
    NodeA* next;
};

struct NodeB {
    int f1;
    int f2;
    int f3;
    NodeB* next;
};

int main() {
    NodeA* node1 = new NodeA();
    NodeB* node2 = new NodeB();

    node1->f1 = 1;
    node1->f2 = 2;

    node2->f1 = 3;
    node2->f2 = 4;
    node2->f3 = 5;

    node1->next = node2;

    return 0;
}