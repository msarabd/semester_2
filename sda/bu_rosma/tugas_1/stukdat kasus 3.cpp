#include <iostream>
using namespace std;

struct NodeA {
    int f1;
    char f2;
    NodeA* next;
};

struct NodeB {
    char f1;
    string f2;
    int f3;
    NodeB* next;
};

int main() {
    NodeA* node1 = new NodeA();
    NodeB* node2 = new NodeB();

    node1->f1 = 1;
    node1->f2 = 'A';    

    node2->f1 = 'B';
    node2->f2 = "Tes";
    node2->f3 = 10;

    node1->next = node2;

    return 0;
}