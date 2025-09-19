#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

// int main() {
//     struct LinkedList *list = ll_create();
//     // print next pointer of the head
//     ll_insert_head(list, 1);
//     ll_print(list);
//     ll_insert_head(list, 2);
//     ll_print(list);
//     ll_insert_tail(list, 3);
//     ll_print(list);
//     ll_insert_at(list, 4, 1);
//     ll_print(list);
//     ll_insert_at(list, 5, 3);
//     ll_print(list);
//     ll_del_at(list, 2);
//     ll_print(list);
//     ll_del_at(list, 0);
//     ll_print(list);
//     ll_del_at(list, 2);
//     ll_print(list);
//     ll_del_at(list, 0);
//     printf("Length: %d\n", list->length);
//     ll_print(list);
// }

struct LinkedList* ll_create() {
    struct LinkedList *list = (struct LinkedList*) malloc(sizeof(struct LinkedList));

    struct Node *head = (struct Node*) malloc(sizeof(struct Node));
    head->prev = NULL;
    struct Node *tail = (struct Node*) malloc(sizeof(struct Node));
    tail->next = NULL;

    head->next = tail;
    tail->prev = head;

    list->head = head;
    list->tail = tail;
    list->length = 0;
    
    return list;
}

void node_destroy(struct Node *node) {
    free(node);
}

void ll_destroy(struct LinkedList *list) {
    struct Node *cur = list->head;
    while (cur) {
        struct Node *temp = cur->next;
        node_destroy(cur);
        cur = temp;
    }
    free(list);
}

void ll_print(struct LinkedList *list) {
    printf("[");
    struct Node *cur = list->head->next;
    while(cur->next != NULL) {
        printf("%d, ", cur->data);
        cur = cur->next;
    }
    if (list->length != 0) {
        printf("\b\b");
    }
    printf("]\n");
}

struct Node *ll_insert_after(struct LinkedList *list, struct Node *node, int val) {
    struct Node *new_node = (struct Node*) malloc(sizeof(struct Node));
    new_node->data = val;
    new_node->next = node->next;
    node->next = new_node;
    new_node->prev = node;
    new_node->next->prev = new_node;
    list->length++;

    return new_node;
}

void ll_insert_head(struct LinkedList *list, int val) {
    ll_insert_after(list, list->head, val);
}

void ll_insert_tail(struct LinkedList *list, int val) {
    ll_insert_after(list, list->tail->prev, val);
}

void ll_insert_at(struct LinkedList *list, int val, int index) {
    if (index >= list->length) {
        ll_insert_tail(list, val);
        return;
    }
    struct Node *cur = list->head;
    for (int i = 0; i < index; i ++) {
        cur = cur->next;
    }
    ll_insert_after(list, cur, val);
}

struct Node *ll_get_node(struct LinkedList *list, int index) {
    if (index >= list->length) {
        return NULL;
    }
    struct Node *cur = list->head->next;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur;
}

int *ll_get(struct LinkedList *list, int index) {
    if (index >= list->length) {
        return NULL;
    }
    return &ll_get_node(list, index)->data;
}

void ll_del_node(struct LinkedList *list, struct Node *node) {
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node_destroy(node);
    list->length--;
}

int ll_del_at(struct LinkedList *list, int index) {
    if (index >= list->length) {
        return -1;
    }
    ll_del_node(list, ll_get_node(list, index));
    return 1;
}

int ll_update_at(struct LinkedList *list, int val, int index) {
    if (index >= list->length) {
        return -1;
    }
    ll_get_node(list, index)->data = val;
    return 1;
}

int to_string(struct LinkedList *list, char *buffer, size_t size) {
    if (size < 2) {
        return -1; // Not enough space for at least "[]"
    }
    buffer[0] = '[';
    size_t pos = 1;

    struct Node *cur = list->head->next;
    while (cur != list->tail) {
        int written = snprintf(buffer + pos, size - pos, "%d", cur->data);
        if (written < 0 || (size_t)written >= size - pos) {
            return -1; // Buffer overflow
        }
        pos += written;
        if (cur->next != list->tail) {
            if (pos >= size - 1) {
                return -1; // Not enough space for comma
            }
            buffer[pos++] = ',';
            buffer[pos++] = ' ';
        }
        cur = cur->next;
    }

    if (pos >= size - 1) {
        return -1; // Not enough space for closing bracket
    }
    buffer[pos++] = ']';
    buffer[pos] = '\0'; // Null-terminate the string

    return pos; // Return the number of characters written
}