#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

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

    cout << "---Character Frequencies---\n";
    for(auto const& it : freq){
        if(it.first == '\n'){
            cout << "'\\n' :  " << it.second << endl; 
        }
        else cout << "'" << it.first << "'  :  " << it.second << endl; 
    }
    return 0;
}