#ifndef LINKED_LIST_H
#define LINKED_LIST_H

struct Node {
    int data;
    struct Node *next;
    struct Node *prev;
};

struct LinkedList {
    struct Node *head;
    struct Node *tail;
    int length;
};

// Creates a new linked list.
struct LinkedList* ll_create();

// Destroys a linked list node and frees all memory.
void node_destroy(struct Node *node);

// Destroys a linked list and frees all memory.
void ll_destroy(struct LinkedList *list);

// Prints the linked list.
void ll_print(struct LinkedList *list);

// Inserts a new node after the given node.
struct Node *ll_insert_after(struct LinkedList *list, struct Node *node, int val);

// Inserts a new node at the head of the linked list.
void ll_insert_head(struct LinkedList *list, int val);

// Inserts a new node at the tail of the linked list.
void ll_insert_tail(struct LinkedList *list, int val);

// Inserts a new node at the given index. If the index is out of bounds, the node
// is inserted at the tail of the linked list.
void ll_insert_at(struct LinkedList *list, int val, int index);

// Returns the node at the given index.
struct Node *ll_get_node(struct LinkedList *list, int index);

// Returns the value at the given index.
int *ll_get(struct LinkedList *list, int index);

// Updates the value at the given index. Returns -1 if the index is out of bounds.
int ll_update_at(struct LinkedList *list, int val , int index);

// Removes a node from a linked list. Assumes the node isn't the head or the tail
// of the linked list.
void ll_del_node(struct LinkedList *list, struct Node *node);

// Removes a node at the given index. Returns -1 if the index is out of bounds.
int ll_del_at(struct LinkedList *list, int index);

int to_string(struct LinkedList *list, char *buffer, size_t buffer_size);

#endif