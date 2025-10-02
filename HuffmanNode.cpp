#include <bits/stdc++.h>
using namespace std;

// Node
struct HuffmanNode {
    char ch;
    int freq;
    HuffmanNode *left, *right;
    HuffmanNode(char c, int f) {
        ch = c; freq = f;
        left = right = nullptr;
    }
};

// Min-heap
struct Compare {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        return a->freq > b->freq;
    }
};

// Preorder
void generateCodes(HuffmanNode* root, string code, vector<string>& codes) {
    if (!root) return;
    if (root->ch != '$') codes.push_back(code);
    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

// Build tree
vector<string> getHuffmanCodes(const string& chars, const vector<int>& freqs) {
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> minHeap;
    for (int i = 0; i < chars.size(); i++)
        minHeap.push(new HuffmanNode(chars[i], freqs[i]));

    while (minHeap.size() > 1) {
        HuffmanNode* left = minHeap.top(); minHeap.pop();
        HuffmanNode* right = minHeap.top(); minHeap.pop();
        HuffmanNode* parent = new HuffmanNode('$', left->freq + right->freq);
        parent->left = left; parent->right = right;
        minHeap.push(parent);
    }

    vector<string> codes;
    generateCodes(minHeap.top(), "", codes);
    return codes;
}

int main() {
    string chars = "abcdef";
    vector<int> freqs = {5, 9, 12, 13, 16, 45};

    vector<string> codes = getHuffmanCodes(chars, freqs);

    for (string code : codes) cout << code << " ";
    cout << endl;
}
