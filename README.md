# Text Search Engine

A lightweight text search engine written in C17, using
a binary search tree (BST) and linked lists to build
an inverted index for efficient word searches.

## Features

### Implemented
- Text file reading and word tokenization.
- Dynamic memory allocation for strings.
- String-based binary search tree.
- Singly linked list implementation.
- Recursive tree traversal and search.
- Automated compilation using Make.

### In Development
- Inverted index construction.
- Tracking word occurrences using linked lists.
- Interactive word search.
- Case-insensitive search.
- Improved error handling and memory management.
- Integration tests and performance analysis.

## Architecture

Each unique word is stored in a BST node.
A linked list will store the positions where
that word appears in the text.

For example, the text "hello world hello" produces:

```text
    hello -> [0, 2]
        \
        world -> [1]
```

## Project Structure

```text
text-search-engine/
├── BST/             # Binary search tree
├── Linked_list/     # Linked list
├── Process_file/    # File processing and tokenization
├── main.c           # Program entry point
├── makefile         # Build system
└── build/           # Generated object files
```

## Requirements

- GCC with C17 support
- GNU Make

## Build and Run

Clone the repository:

```bash
git clone https://github.com/Netanel-Shen/text-search-engine.git
cd text-search-engine
```

Compile:

```bash
make
```

Run:

```bash
./main text.txt
```

Clean generated files:

```bash
make clean
```

## Technical Concepts

- Data structures and algorithms
- Pointers and double pointers
- Dynamic memory management
- Recursion
- String manipulation
- File processing
- Modular programming
- Compilation and linking

## Future Improvements

- Self-balancing BST (AVL tree)
- Multiple file support
- Phrase searching
- Search performance benchmarking
- Improved tokenization

## Project Status

Currently in active development.
The individual data structures and tokenizer are implemented,
while search index integration is in progress.
