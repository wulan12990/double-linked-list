#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* head = NULL;
Node* tail = NULL;

void insertFirst(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL)
        head->prev = newNode;
    else
        tail = newNode;

    head = newNode;
}

void insertLast(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = tail;

    if (tail != NULL)
        tail->next = newNode;
    else
        head = newNode;

    tail = newNode;
}

void insertNext(int key, int data) {
    Node* temp = head;

    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        cout << "Node tidak ditemukan\n";
        return;
    }

    Node* newNode = new Node();
    newNode->data = data;

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = newNode;
    else
        tail = newNode;

    temp->next = newNode;
}

void deleteFirst() {
    if (head == NULL) {
        cout << "List kosong\n";
        return;
    }

    Node* temp = head;
    head = head->next;

    if (head != NULL)
        head->prev = NULL;
    else
        tail = NULL;

    delete temp;
}


void deleteLast() {
    if (tail == NULL) {
        cout << "List kosong\n";
        return;
    }

    Node* temp = tail;
    tail = tail->prev;

    if (tail != NULL)
        tail->next = NULL;
    else
        head = NULL;

    delete temp;
}

void deleteNode(int key) {
    Node* temp = head;

    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        cout << "Node tidak ditemukan\n";
        return;
    }

    if (temp == head)
        deleteFirst();
    else if (temp == tail)
        deleteLast();
    else {
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
    }
}

void display() {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}

int main() {

    insertFirst(10);
    insertFirst(5);
    insertLast(20);
    insertLast(25);

    cout << "Data awal: ";
    display();

    insertNext(10, 15);
    cout << "Setelah insertNext: ";
    display();

    deleteFirst();
    cout << "Setelah deleteFirst: ";
    display();

    deleteLast();
    cout << "Setelah deleteLast: ";
    display();

    deleteNode(15);
    cout << "Setelah deleteNode 15: ";
    display();

    return 0;
}