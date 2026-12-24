#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node {
int ch;
long long freq;
Node *left, *right, *next;
};

Node* head = NULL;

void insertSorted(Node* n) {
    if (head == NULL || n->freq < head->freq) {
n->next = head;
        head = n;
        return;
    }
    Node* p = head;
    while (p->next != NULL && p->next->freq <= n->freq) p = p->next;
    n->next = p->next;
    p->next = n;
}

Node* removeFirst() {
    Node* n = head;
    head = head->next;
    return n;
}

Node* buildTree(long long freq[]) {
    head = NULL;
    for (int i = 0; i < 256; i++)
        if (freq[i] > 0)
            insertSorted(new Node{ i, freq[i], NULL, NULL, NULL });

    if (head == NULL) return NULL;

    while (head->next != NULL) {
        Node* a = removeFirst();
        Node* b = removeFirst();
        insertSorted(new Node{ 0, a->freq + b->freq, a, b, NULL });
    }
    return removeFirst();
}

void getCodes(Node* n, string code, string codes[]) {
    if (n == NULL) return;

    if (n->left == NULL)
        codes[n->ch] = code;

    getCodes(n->left, code + "0", codes);
    getCodes(n->right, code + "1", codes);
}

void freeTree(Node* n) {
    if (n == NULL) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}
    
    

