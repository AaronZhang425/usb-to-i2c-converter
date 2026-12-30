/**
 * @file deque.c
 * @brief Lorem ipsum dolrem sit amet
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "deque.h"

/**
 * @return New deque pointer
 */
struct deque *new_deque(void) {
    return calloc(1, sizeof(struct deque));

}

void destroy_deque(struct deque *list) {
    if (!list) {
        return;

    }

    // If there is no head, simply free the list. Otherwise, do it at the end
    if (!list->head) {
        free(list);
        return;

    }

    struct deque_node *current = list->head;
    struct deque_node *prev = NULL;

    // Loop down each node and free the node data and the node
    while (current) {
        prev = current;
        current = current->next;

        free(prev->data);
        free(prev);

    }

    free(list);

}

// Makes a copy of the data and adds it to the head
int add_to_head_cpy_deque(
    struct deque *list,
    void *data_to_cpy,
    size_t data_size
) {
    if (!list) {
        return -1;

    }

#ifdef DEQUE_SIZE_LIMIT // Limit the deque size so heap does not run out
    if (list->size == DEQUE_SIZE_LIMIT) {
        return -1;

    }
#endif

    struct deque_node *new_node = calloc(1, sizeof(struct deque_node));

    if (!new_node) {
        return -1;

    }

    void *data_copy = calloc(1, data_size);

    if (!data_copy) {
        free(new_node);
        return -1;

    }

    memcpy(data_copy, data_to_cpy, data_size);

    new_node->data = data_copy;

    new_node->prev = NULL;
    new_node->next = list->head;

    if (list->head) {
        list->head->prev = new_node;

    } else {
        list->tail = new_node;

    }
    
    list->head = new_node;

    list->size++;

    return 0;

}

int add_to_head_no_cpy_deque(struct deque *list, void *data) {
    if (!list) {
        return -1;

    }

#ifdef DEQUE_SIZE_LIMIT
    if (list->size == DEQUE_SIZE_LIMIT) {
        return -1;

    }
#endif

    struct deque_node *new_node = calloc(1, sizeof(struct deque_node));
    
    new_node->data = data;
    new_node->next = list->head;
    new_node->prev = NULL;

    list->head = new_node;

    list->size++;

    return 0;

}

void *poll_head_deque(struct deque *list) {
    if (!list) {
        return NULL;

    }
    
    // Guard for if deqeue is empty
    if (!list->head) {
        return NULL;

    }

    struct deque_node *old_head = list->head;
    list->head = old_head->next;
    
    // If deqeue is now empty    
    if (!list->head) {
        list->tail = NULL;
        
    }
    
    void *data = old_head->data;

    free(old_head);

    list->size--;

    return data;

}

// Makes a copy of data and adds the copy to the tail
int add_to_tail_cpy_deque(
    struct deque *list,
    void *data_to_cpy,
    size_t data_size
) {
    if (!list) {
        return -1;

    }

#ifdef DEQUE_SIZE_LIMIT // Limit deque size so heap does not run out
    if (list->size == DEQUE_SIZE_LIMIT) {
    return -1;

    }
#endif

    struct deque_node *new_node = calloc(1, sizeof(struct deque_node));

    if (!new_node) {
        return -1;

    }

    void *data_copy = calloc(1, data_size);

    if (!data_copy) {
        free(new_node);
        return -1;

    }

    memcpy(data_copy, data_to_cpy, data_size);

    new_node->data = data_copy;
    
    new_node->next = NULL;
    new_node->prev = list->tail;

    if (list->tail) {
        list->tail->next = new_node;

    } else {
        list->head = new_node;

    }

    list->tail = new_node;

    list->size++;

    return 0;

}

// Adds the pointer to the deque tail without copying the contents
int add_to_tail_no_cpy_deque(struct deque *list, void *data) {
    if (!list) {
        return -1;

    }

#ifdef DEQUE_SIZE_LIMIT // Limit deque size to not overflow the heap
    if (list->size == DEQUE_SIZE_LIMIT) {
        return -1;

    }
#endif

    struct deque_node *new_node = calloc(1, sizeof(struct deque_node));

    if (!new_node) {
        return -1;

    }

    new_node->data = data;
    new_node->prev = list->tail;
    new_node->next = NULL;
    
    list->tail = new_node;

    list->size++;

    return 0;

}

void *poll_tail_deque(struct deque *list) {
    if (!list) {
        return NULL;

    }
    
    if (!list->tail) {
        return NULL;

    }

    struct deque_node *old_tail = list->tail;
    
    list->tail = old_tail->prev;

    if (!list->tail) {
        list->head = NULL;

    }

    void *data = old_tail->data;

    free(old_tail);

    // Update the size of the list
    list->size--;

    return data;

}