#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>

using namespace std;

struct Node{
    char ch;
    int freq;
    Node* left, *right;

    Node(char c, int f){
        ch = c;
        freq = f;
        left = nullptr;
        right = nullptr;
    }
};

struct Compare{
    bool operator()(Node* left, Node* right){
        return (left->freq > right->freq);
    }
};

unordered_map<char, int> FrequencyMap(const string& filename){
    unordered_map<char, int> freq;
    char ch;
    ifstream file(filename);

    if(!(file.is_open())){
        cerr << "Error: Could not open the file " << filename << endl;
        return freq;
    }

    while(file.get(ch)) freq[ch]++;
    file.close();
    return freq;
}

int main(){
    string filename = "input.txt";
    unordered_map<char, int> freq = FrequencyMap(filename);
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for(auto const& it : freq){
        pq.push(new Node(it.first, it.second));
    }

    while(pq.size()!=1){
        Node* left = pq.top();
        pq.pop();
        Node* right = pq.top();
        pq.pop();
        Node* top = new Node('\0', (left->freq + right->freq));
        top->left = left;
        top->right = right;
        pq.push(top);
    }

    Node* root = pq.top();

    cout << "Huffman Tree successfully built in memory" << endl;
    cout << "Root node frequency (total characters): " << root->freq << endl;

    return 0;
}