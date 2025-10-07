#include <iostream>
#include <string>
#include <cstdlib> 

using namespace std;

struct Node {
    string document;
    Node* next;
};

void enqueue(Node*& front, Node*& rear, string document) {
    Node* newNode = new Node;
    newNode->document = document;
    newNode->next = nullptr;

    if (front == nullptr) {
        front = rear = newNode;
    } 
    else {
        rear->next = newNode;
        rear = newNode;
    }
}

string dequeue(Node*& front, Node*& rear) {
    if (front == nullptr) return ""; 

    Node* temp = front;
    string document = temp->document;

    front = front->next;
    
    if (front == nullptr) {
        rear = nullptr;
    }
    delete temp;
    return document;
}

void processAllDocuments(Node*& front, Node*& rear) {
    while (front != nullptr) {
        string document = dequeue(front, rear);
        cout << "Memproses: " << document << endl;
    }
}

int main() {
    Node* front = nullptr;
    Node* rear = nullptr;

    enqueue(front, rear, "Document1.pdf");
    enqueue(front, rear, "Report.docx");
    enqueue(front, rear, "Presentation.pptx");
    enqueue(front, rear, "Dokumen Final.doc");

    cout << "Memulai pemrosesan antrian printer:" << endl;
    processAllDocuments(front, rear);

    return 0;
}