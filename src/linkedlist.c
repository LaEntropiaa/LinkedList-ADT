#include "linkedlist.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <strings.h>

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

struct LinkedList {
    size_t len;
    size_t elem_size;
    Node *head;
};

LinkedListErr linkedlist_create(LinkedList **out, size_t elem_size) {
    if (out == NULL) {
        return LLIST_NULL;
    }

    if (elem_size < 1) {
        return LLIST_INVALID_SIZE;
    }

    LinkedList *new = malloc(sizeof(LinkedList));
    if (new == NULL) {
        return LLIST_ALLOC;
    }
    new->elem_size = elem_size;
    new->len = 0;
    new->head = NULL;

    *out = new;
    return LLIST_OK;
}

LinkedListErr linkedlist_destroy(LinkedList *ll) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    Node *current = ll->head;
    if (ll->head == NULL) {
        free(ll);
        return LLIST_OK;
    }
    while(current->next != NULL) {
        free(current->data);
        Node *next = current->next;
        free(current);
        current = next;
    }
    free(current->data);
    free(current);
    free(ll);

    return LLIST_OK;
}

LinkedListErr linkedlist_append(LinkedList *ll, void *data) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    if (data == NULL) {
        return LLIST_NULL_ARG;
    }

    Node *current = ll->head;
    if (ll->head != NULL) {
        while(current->next != NULL) {
            current = current->next;
        }
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return LLIST_ALLOC;
    }

    new_node->data = malloc(ll->elem_size);
    if (new_node->data == NULL) {
        free(new_node);
        return LLIST_ALLOC;
    }

    memcpy(new_node->data, data, ll->elem_size);
    new_node->next = NULL;
    
    if (ll->head == NULL) {
        ll->head = new_node;
    } else {
        current->next = new_node;
    }
    ll->len = ll->len + 1;

    return LLIST_OK;
}

LinkedListErr linkedlist_get(const LinkedList *ll, size_t index, void *val) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    if (val == NULL) {
        return LLIST_NULL_ARG;
    }

    if (index >= ll->len) {
        return LLIST_OUT_OF_BOUNDS;
    }

    Node *current = ll->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }

    memcpy(val, current->data, ll->elem_size);

    return LLIST_OK;
}

LinkedListErr linkedlist_delete(LinkedList *ll, size_t index) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    if (index >= ll->len) {
        return LLIST_OUT_OF_BOUNDS;
    }

    Node *before = NULL;
    Node *current = ll->head;
    for (size_t i = 0; i < index; i++) {
        before = current;
        current = current->next;
    }

    // Take the node OUT of the list, if before is NULL that means
    // is the head we are talking about so the change is different
    if (before == NULL) {
        ll->head = current->next;
    } else {
        // If its last current-next is just NULL so is okay
        before->next = current->next;
    }

    // Fuck them dangling pointers
    free(current->data);
    free(current);
    ll->len = ll->len - 1;

    return LLIST_OK;
}

LinkedListErr linkedlist_insert(LinkedList *ll, size_t index, void *val) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    if (index > ll->len) {
        return LLIST_OUT_OF_BOUNDS;
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return LLIST_ALLOC;
    }

    new_node->data = malloc(ll->elem_size);
    if (new_node->data == NULL) {
        free(new_node);
        return LLIST_ALLOC;
    }

    memcpy(new_node->data, val, ll->elem_size);
    
    // is head
    if (index == 0) {
        new_node->next = ll->head;
        ll->head = new_node;
    } else { // also works for the end althoug append should be used for that i guess
        Node *current = ll->head;

        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }

        Node *next = current->next;
        current->next = new_node;
        new_node->next = next;
    }

    ll->len = ll->len + 1;

    return LLIST_OK;
}

LinkedListErr linkedlist_len(const LinkedList *ll, size_t *out) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    *out = ll->len;
    return LLIST_OK;
}

LinkedListErr linkedlist_pop(LinkedList *ll, size_t index, void *out) {
    if (ll == NULL) {
        return LLIST_NULL;
    }

    if (out == NULL) {
        return LLIST_NULL_ARG;
    }

    if (index >= ll->len) {
        return LLIST_OUT_OF_BOUNDS;
    }

    Node *before = NULL;
    Node *current = ll->head;
    for (size_t i = 0; i < index; i++) {
        before = current;
        current = current->next;
    }

    if (index == 0) {
        ll->head = current->next;
    } else {
        // If its last current-next is just NULL so is okay
        before->next = current->next;
    }

    memcpy(out, current->data, ll->elem_size);
    // Fuck them dangling pointers
    free(current->data);
    free(current);
    ll->len = ll->len - 1;

    return LLIST_OK;

}
