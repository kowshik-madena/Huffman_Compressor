#include <iostream>
#include <fstream>
#include <string>
#include <map>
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

map<char, int> FrequencyMap(const string& filename){
    map<char, int> FreqMap;
    char ch;
    ifstream file(filename, ios::binary);

    if(!(file.is_open())){
        cerr << "Error: Could not open the file " << filename << endl;
        return FreqMap;
    }

    while(file.read(&ch,1)) FreqMap[ch]++;
    file.close();
    return FreqMap;
}

Node* generateTree(map<char, int>& FreqMap){
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for(auto const& it : FreqMap){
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

    return pq.top();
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

void freeTree(Node* root){
    if(!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void compressFile(const string& inFileName, const string& outFileName, unordered_map<char, string>& HuffmanCodes, map<char, int>& FreqMap){
    ifstream infile(inFileName, ios::binary);
    ofstream outfile(outFileName, ios::binary);

    if(!infile.is_open()){
        cerr << "Error opening input file for compression" << endl;
        return; 
    }
    if(!outfile.is_open()){
        cerr << "Error opening output file for compression" << endl;
        return;
    }

    int map_size = FreqMap.size();
    outfile.write(reinterpret_cast<const char*>(&map_size), sizeof(map_size));
    for(auto const& it : FreqMap){
        outfile.put(it.first);
        outfile.write(reinterpret_cast<const char*>(&(it.second)), sizeof(it.second));
    }

    unsigned char temp = 0;
    int bit_count = 0;
    char ch;

    while(infile.read(&ch, 1)){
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
}

void decompressFile(const string& inFileName, const string& outFileName){
    ifstream infile(inFileName, ios::binary);
    ofstream outfile(outFileName, ios::binary);

    if(!infile.is_open()){
        cerr << "Error opening input file for decompression" << endl;
        return;
    }
    if(!outfile.is_open()){
        cerr << "Error opening output file for decompression" << endl;
        return;
    }

    int map_size;
    infile.read(reinterpret_cast<char*>(&map_size), sizeof(map_size));
    map<char, int> FreqMap;
    char ch;
    int freq;
    for(int i=0; i<map_size; i++){
        infile.read(&ch,1);
        infile.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        FreqMap[ch] = freq;
    }

    Node* root = generateTree(FreqMap);
    Node* curr = root;
    int total_chars = root->freq, decoded_chars = 0, bit;
    char byte;

    while(infile.read(&byte,1) && decoded_chars < total_chars){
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
    freeTree(root);
}

int main(int argc, char* argv[]){
    if(argc!=4){
        cout << "Usage: ./huffzip [compress/decompress] [input_file] [output_file]" << endl;
        return 1;
    }

    string mode, input_filename, output_filename;
    mode = argv[1];
    input_filename = argv[2];
    output_filename = argv[3];

    if(mode=="compress"){
        map<char, int> FreqMap = FrequencyMap(input_filename);
        Node* root = generateTree(FreqMap);
        unordered_map<char, string> HuffmanCodes;
        generateCodes(root, "", HuffmanCodes);
        compressFile(input_filename, output_filename, HuffmanCodes, FreqMap);
        freeTree(root);
    }
    else{
        if(mode=="decompress"){
            decompressFile(input_filename, output_filename);
        }
        else cout << "Invalid mode. Use 'compress' or 'decompress'." << endl;
    }

    return 0;
}