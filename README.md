# Huffman File Compressor (`huffzip`)

A high-performance, command-line utility written in C++ that losslessly compresses and decompresses files using the **Huffman Coding** algorithm.

## Features
* **Custom Data Structures:** Implements a custom Min-Heap (via `std::priority_queue`) to construct optimal Huffman trees.
* **Bitwise Operations:** Utilizes bit-shifting and masking to pack variable-length prefix codes into 8-bit memory buffers, ensuring true file size reduction.
* **Strict Binary Handling:** Safely processes files in raw binary mode (`ios::binary`) to prevent OS-level data corruption, meaning it works on `.txt`, `.bmp`, and other raw data formats.
* **Header Serialization:** Embeds the frequency map into the compressed file header, allowing for true standalone decompression without the original text file.

## How to Build
To compile the program from the source code, open your terminal in the project directory and run:
`g++ main.cpp -o huffzip`

## Usage

**To Compress a File:**
`./huffzip compress [input_file] [output_file.bin]`
*Example:* `./huffzip compress input.txt compressed.bin`

**To Decompress a File:**
`./huffzip decompress [compressed_file.bin] [output_file.txt]`
*Example:* `./huffzip decompress compressed.bin restored.txt`

## Under the Hood
1. **Frequency Analysis:** Scans the input file to count the occurrences of each byte.
2. **Tree Construction:** Builds a Huffman Tree where the most frequent characters are placed near the root, receiving the shortest binary codes (e.g., 2-3 bits).
3. **Encoding:** Traverses the tree to generate unique prefix codes, maps them to the characters, and bit-packs them into the output `.bin` file alongside the frequency dictionary.
4. **Decoding:** Reads the frequency dictionary from the `.bin` file, rebuilds the exact same tree, and parses the bitstream to flawlessly reconstruct the original file.