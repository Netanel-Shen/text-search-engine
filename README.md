# Text Search Engine

A simple text search engine written in C. I built this project to practice data structures, pointers, dynamic memory allocation, and working with files in C.

## What does it do?

- Reads a text file and indexes its words.
- Searches for a word and displays all the positions where it appears.
- Displays statistics such as the number of words and lines, the longest word, its length, and its positions.
- Provides a simple menu for searching, viewing statistics, and exiting.

## How it works

The program uses a binary search tree (BST) to store unique words. Each node has a linked list that stores all the positions of that word in the file.

For example, given the text `hello world hello`, the tree looks like this:

```text
hello -> [0, 2]
    \
     world -> [1]
```

The file is indexed when the program starts, so it doesn't need to read the file again every time you search for a word. Word positions start at 0.

## Project Structure

```text
text-search-engine/
|-- BST/              # Binary search tree
|-- Linked_list/      # Linked list of word positions
|-- Process_file/     # Reading and indexing the file
|-- interface/        # Menu and user input
|-- tests/            # Automated tests
|-- main.c            # Main program
|-- makefile          # Compilation and testing
|-- text.txt          # Example text file
`-- build/            # Generated build files
```

## How to run

You need GCC and Make installed on Linux or WSL.

```bash
git clone https://github.com/Netanel-Shen/text-search-engine.git
cd text-search-engine
make
./main text.txt
```

After indexing the file, the program displays the following menu:

```text
[1] Search word
[2] Show stats
[3] Exit
Your choice:
```

You can also use your own text file instead of `text.txt`.

## Tests

The project includes 10 automated tests for the linked list, BST, and file indexing.

```bash
make test
```

The file-indexing tests still need to be updated to match the new `fill_tree` function name.

## Future improvements

- Improve error handling and memory management.
- Support longer words and lines, and handle empty lines safely.
- Make searches case-insensitive.
- Improve statistics and add more tests.
- Balance the BST to improve search performance in the worst case.

This project is still in development.
