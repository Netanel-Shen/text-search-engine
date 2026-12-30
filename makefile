CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wstrict-prototypes -Wwrite-strings -g -O0

BUILD = build

main: $(BUILD)/main.o $(BUILD)/BST.o $(BUILD)/linked_list.o $(BUILD)/process_file.o $(BUILD)/interface.o
	$(CC) $^ -o main

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: main.c | $(BUILD)
	$(CC) $(CFLAGS) -c main.c -o $@

$(BUILD)/BST.o: BST/BST.c BST/BST.h | $(BUILD)
	$(CC) $(CFLAGS) -c BST/BST.c -o $@

$(BUILD)/linked_list.o: Linked_list/linked_list.c Linked_list/linked_list.h | $(BUILD)
	$(CC) $(CFLAGS) -c Linked_list/linked_list.c -o $@

$(BUILD)/process_file.o: Process_file/process_file.c Process_file/process_file.h | $(BUILD)
	$(CC) $(CFLAGS) -c Process_file/process_file.c -o $@

$(BUILD)/interface.o: interface/interface.c interface/interface.h Process_file/process_file.h BST/BST.h| $(BUILD)
	$(CC) $(CFLAGS) -c interface/interface.c -o $@

.PHONY: test
.PHONY: clean


test: $(BUILD)/BST.o $(BUILD)/linked_list.o $(BUILD)/process_file.o
	$(CC) $(CFLAGS) tests/test_project.c $^ -o $(BUILD)/test_project
	./$(BUILD)/test_project

clean:
	rm -rf $(BUILD) main
