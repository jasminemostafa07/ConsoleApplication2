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
    
   void compressfile(string name) {
       ifstream in(name.c_str(), ios::binary);
       if (!in) { cout << "cannot open file\n"; return; }


       string text;
       long long freq[256] ={0};
       char c ;
       while (in.get(c)){
            text += c;
           freq[(unsigned char)c]++;
       }


       string code [256];
       node* root = buildTree(freq);
       getCodes(root,"", codes);
       if(root != NULL && root->left == NULL) codes[root->ch]= "0";
       freeTree(root);


       ofstream cod((name + ".cod").c_str());
       for(int i = 0; i < 256; i++)
           if (freq[i] > 0) {
           cod << i << "" << freq[i] <<""<< codes[i] << "\n";
           cout << "byte" << i << " freq " << freq[i] << " code " << codes[i] << "\n";
           }


       ofstream out ((name + ".com").c_str(), ios ::binary);
       int byte = 0, count = 0;
       for (size_t i = 0;  i < text.size(); i++) {
           string code = codes[(unsigned char)text[i]];
           for (size_t j = 0; j < code.size(); j++) {
           byte = byte * 2 +(code[j] - "0");
               count++;
               if(count == 8) {
              out.put((char)byte);
              byte = 0;
              count = 0;
               }
           }
       }
     if (count > 0) out.put((char)(byte << (8 - count)));
       
       count << "compression done\n";
   }


            
       
           

