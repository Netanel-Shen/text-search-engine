# Text Search Engine

A lightweight command-line text search engine written in C17. It builds an in-memory inverted index using a binary search tree (BST) and singly linked lists, allowing multiple word searches without rescanning the input file.

## Features

- Reads and tokenizes a text file.
- Builds an inverted index with one BST node per unique word.
- Stores all zero-based word positions in linked lists, including repeated occurrences.
- Supports interactive, exact-word searches and reports matching positions.
- Uses dynamic memory allocation and releases the index on normal program exit.
- Includes automated unit and integration tests using `assert`.
- Uses GNU Make to automate compilation and testing.

## Architecture

The input file is tokenized once when the program starts. Each distinct word is stored in a BST node, and its linked list contains the positions where that word appears in the file.

For example, the text `hello world hello` produces:

```text
hello -> [0, 2]
    \
     world -> [1]
```

Repeated queries search the in-memory tree rather than reading the original file again.

## Project Structure

```text
text-search-engine/
|-- BST/              # Binary search tree and word index
|-- Linked_list/      # Word occurrence lists
|-- Process_file/     # File processing and tokenization
|-- tests/            # Automated unit and integration tests
|-- main.c            # Command-line interface and program entry point
|-- makefile          # Build and test targets
|-- text.txt          # Example input file
`-- build/            # Generated build files
```

## Requirements

- GCC with C17 support
- GNU Make
- Linux or Windows Subsystem for Linux (WSL)

## Build and Run

```bash
git clone https://github.com/Netanel-Shen/text-search-engine.git
cd text-search-engine
make
./main text.txt
```

Enter a word to search the indexed file. For example, using the included sample file:

```text
Index created successfully.
Enter a word: you
Found at indexes: 3, 8
Enter a word: missing
Word not found
```

Word positions are zero-based. Type `exit` to terminate the program.

## Testing

Run the automated tests:

```bash
make test
```

The test suite contains 10 unit and integration tests covering linked list operations, BST insertion and search, repeated words, file indexing, empty trees, and empty files.

To remove generated build files:

```bash
make clean
```

## Performance

Let `U` be the number of unique indexed words, `h` the height of the BST, and `k` the number of occurrences of a queried word.

- Lookup requires O(h) string comparisons, plus O(k) to print all matching positions.
- A reasonably distributed BST can have logarithmic height, but an unbalanced tree may degrade to O(U).
- The current linked list implementation appends occurrences by traversing the list, which can become expensive for frequently repeated words.

## Current Limitations and Future Improvements

- Supports one input file per run and keeps the index in memory.
- Searches are currently case-sensitive.
- Improve handling of long input, empty lines, and allocation failures.
- Improve occurrence insertion performance and add more edge-case tests.
- Add a self-balancing tree (AVL) and support for multiple files.

## Project Status

The core indexing and interactive search functionality is implemented. The project remains in active development, with a focus on robustness, testing, and performance.
