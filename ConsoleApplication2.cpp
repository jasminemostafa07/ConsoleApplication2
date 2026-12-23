#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node {
    int ch;
    long long freq;
    Node* left, * right, * next;   // next is used by the linked list
};

Node* head = NULL;               // list sorted by frequency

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

    if (head == NULL) return NULL;             // empty file

    while (head->next != NULL) {
        Node* a = removeFirst();
        Node* b = removeFirst();
        insertSorted(new Node{ 0, a->freq + b->freq, a, b, NULL });
    }
    return removeFirst();
}

void getCodes(Node* n, string code, string codes[]) {
    if (n == NULL) return;

    if (n->left == NULL)                 // reached a character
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

void compressFile(string name) {
    ifstream in(name.c_str(), ios::binary);
    if (!in) { cout << "Cannot open file\n"; return; }

    // 1) read the file and count frequencies
    string text;
    long long freq[256] = { 0 };
    char c;
    while (in.get(c)) {
        text += c;
        freq[(unsigned char)c]++;
    }

    // 2) build the tree and get the codes
    string codes[256];
    Node* root = buildTree(freq);
    getCodes(root, "", codes);
    if (root != NULL && root->left == NULL) codes[root->ch] = "0";  // one character only
    freeTree(root);

    // 3) save the table: byte, frequency, code
    ofstream cod((name + ".cod").c_str());
    for (int i = 0; i < 256; i++)
        if (freq[i] > 0) {
            cod << i << " " << freq[i] << " " << codes[i] << "\n";
            cout << "byte " << i << "  freq " << freq[i] << "  code " << codes[i] << "\n";
        }

    // 4) write the bits, 8 bits = 1 byte
    ofstream out((name + ".com").c_str(), ios::binary);
    int byte = 0, count = 0;
    for (size_t i = 0; i < text.size(); i++) {
        string code = codes[(unsigned char)text[i]];
        for (size_t j = 0; j < code.size(); j++) {
            byte = byte * 2 + (code[j] - '0');
            count++;
            if (count == 8) {
                out.put((char)byte);
                byte = 0;
                count = 0;
            }
        }
    }
    if (count > 0) out.put((char)(byte << (8 - count)));   // padding

    cout << "Compression done\n";
}

void decompressFile(string name) {
    if (name.size() > 4 && name.substr(name.size() - 4) == ".com")
        name = name.substr(0, name.size() - 4);

    ifstream cod((name + ".cod").c_str());
    ifstream in((name + ".com").c_str(), ios::binary);
    if (!cod || !in) { cout << "Cannot open .com or .cod file\n"; return; }

    // 1) read the table and rebuild the same tree
    long long freq[256] = { 0 }, total = 0, f;
    int ch;
    string code;
    while (cod >> ch >> f >> code) {
        if (ch < 0 || ch > 255 || f <= 0) { cout << "Bad .cod file\n"; return; }
        freq[ch] = f;
        total += f;
    }
    Node* root = buildTree(freq);

    // 2) follow the bits down the tree
    ofstream out(name.c_str(), ios::binary);
    Node* cur = root;
    long long written = 0;
    char c;
    while (written < total && in.get(c)) {
        for (int i = 7; i >= 0 && written < total; i--) {
            if (cur->left != NULL)
                cur = (((unsigned char)c >> i) & 1) ? cur->right : cur->left;
            if (cur->left == NULL) {           // reached a leaf
                out.put((char)cur->ch);
                written++;
                cur = root;
            }
        }
    }
    freeTree(root);

    if (written == total) cout << "Decompression done\n";
    else cout << "The .com file is incomplete\n";
}

int main(int argc, char* argv[]) {
    string option, name;

    if (argc == 3) {
        option = argv[1];
        name = argv[2];
    }
    else {
        cout << "Enter c (compress) or d (decompress): ";
        cin >> option;
        cout << "Enter file name: ";
        cin.ignore();
        getline(cin, name);
    }

    if (option == "c") compressFile(name);
    else if (option == "d") decompressFile(name);
    else cout << "Unknown option\n";
    return 0;
}
