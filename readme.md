DESCRIPTION:
The program is designed for file compression and restoration using the Huffman algorithm. It is implemented in C using dynamic data structures, including binary trees, linked lists, and buffers.

PROJECT STRUCTURE:

    main.c: Entry point; handles command-line argument parsing and file streams.

    huffman.c/h: Core logic for tree construction, encoding, and decoding processes.

    tree.c/h: Implementation of the binary tree and functions for its serialization to a file.

    list.c/h: Linked list implementation used to store tree nodes during the assembly phase.

    buffer.c/h: Dynamic buffer for efficient handling of bit sequences.

BUILDING:
To compile the project, use gcc:
Bash

gcc main.c huffman.c tree.c list.c buffer.c -o huffman_archiver

USAGE:
The program supports two operating modes:

    Compression (Compress):
    ./huffman_archiver c <source_file> <archive_name>
    Example: ./huffman_archiver c input.txt incrypted.txt
    (Note: This also generates an htree_for_... file, which is required for decompression.)

    Decompression (Decompress):
    ./huffman_archiver d <incrypted> <tree_file> <output_file>
    Example: ./huffman_archiver d archive.bin htree_for_input.txt output.txt 
