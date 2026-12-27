#pragma once

#include <stddef.h>

// Intrusive doubly-linked list links shared by the editor object lists.  Most
// node types carry a vtable, so the links live in this non-polymorphic base
// placed after the vtable pointer (or after the primary base).
template <typename T> struct EdListNode {
    T *next;
    T *previous;

    EdListNode() {
        Clear(this);
    }

    // Detaches a node's links; tolerates a NULL node.
    static void Clear(EdListNode *node) {
        if (node != NULL) {
            node->next = NULL;
            node->previous = NULL;
        }
    }
};
