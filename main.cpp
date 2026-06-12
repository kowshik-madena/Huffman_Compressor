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

void generateCodes(Node* root, string code, unordered_map<char, string>& HuffmanCodes){
    if(!root) return;
    if(root->left==nullptr && root->right==nullptr){
        HuffmanCodes[root->ch] = code;
        return;
    }
    generateCodes(root->left, code + "0", HuffmanCodes);
    generateCodes(root->right, code + "1", HuffmanCodes);
}

void compressFile(const string& inFileName, const string& outFileName, unordered_map<char, string>& HuffmanCodes){
    ifstream infile(inFileName);
    ofstream outfile(outFileName, ios::binary);

    if(!infile.is_open()){
        cerr << "Error opening input file for compression" << endl;
        return; 
    }
    if(!outfile.is_open()){
        cerr << "Error opening output file for compression" << endl;
        return;
    }

    unsigned char temp = 0;
    int bit_count = 0;
    char ch;

    while(infile.get(ch)){
        string code = HuffmanCodes[ch];
        for(char bit : code){
            temp = temp << 1;
            if(bit=='1') temp = temp|1;
            bit_count++;
            if(bit_count==8){
                outfile.put(temp);
                temp = 0;
                bit_count = 0;
            }
        }
    }

    if(bit_count){
        temp = temp << (8-bit_count);
        outfile.put(temp);
    }

    infile.close();
    outfile.close();
    cout << "File successfully compressed into " << outFileName << endl;
}

void decompressFile(const string& inFileName, const string& outFileName, Node* root){
    ifstream infile(inFileName, ios::binary);
    ofstream outfile(outFileName);

    if(!infile.is_open()){
        cerr << "Error opening input file for decompression" << endl;
        return;
    }
    if(!outfile.is_open()){
        cerr << "Error opening output file for decompression" << endl;
        return;
    }

    Node* curr = root;
    int total_chars = root->freq, decoded_chars = 0, bit;
    char byte;

    while(infile.get(byte) && decoded_chars < total_chars){
        for(int i=7; i>=0; i--){
            bit = (byte >> i) & 1;
            if(bit==0) curr = curr->left;
            else curr = curr->right;
            if(!curr->left && !curr->right){
                outfile.put(curr->ch);
                curr = root;
                decoded_chars++;
                if(decoded_chars == total_chars) break;
            }
        }
    }
    infile.close();
    outfile.close();
    cout << "File decompressed into " << outFileName << endl;
}

int main(){
    string input_filename = "input.txt";
    unordered_map<char, int> freq = FrequencyMap(input_filename);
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
    unordered_map<char, string> HuffmanCodes;
    generateCodes(root, "", HuffmanCodes);

    cout << "---Generated Huffman Codes---\n";
    for(auto const& it : HuffmanCodes){
        if(it.first=='\n'){
            cout << "'\\n' :  " << it.second << endl;
        }
        else cout << "'" << it.first << "'  :  " << it.second << endl;
    }

    string output_filename = "compressed.bin";
    compressFile(input_filename, output_filename, HuffmanCodes);

    string decoded_filename = "decompressed.txt";
    decompressFile(output_filename, decoded_filename, root);

    return 0;
}