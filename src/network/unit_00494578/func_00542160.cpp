/* compiler: ee-gcc2.96-g */
// Partial layouts from the parser and its callback traversal (00541EF0).
struct Node {
    int type;
    char *value;
    int length;
    char *slots[64];
    Node **children;
    unsigned count;
};

struct Tree {
    char allocationPool[0x8008];
    Node *root;
    Node *stack[256];
    unsigned depth;
};

extern "C" int func_00541DD8(Tree *, Node **out) throw();  // Pop, or clear *out if empty.
extern "C" int func_00541D78(Tree *, Node *) throw();      // Push a non-null node.
extern "C" int func_00542310(Tree *, Node *);              // Free one node and its buffers.

// Release the parser tree in postorder. The caller (005410A0) frees the context.
extern "C" int func_00542160(Tree *tree) {
    Node *previous = 0;
    Node *node = 0;

    // Discard the old traversal stack before starting at the root.
    int status = func_00541DD8(tree, &node);
    if (status) return status;
    while (node) {
        status = func_00541DD8(tree, &node);
        if (status) return status;
    }
    if (tree->root) {
        status = func_00541D78(tree, tree->root);
        if (status) return status;

        do {
            status = func_00541DD8(tree, &node);
            if (status) return status;
            if (!node) break;

            // Resume after the last child freed, or start at zero on first visit.
            unsigned i = 0;
            unsigned next = 0;
            for (; i < node->count; ++i) {
                if (previous == node->children[i]) {
                    next = i + 1;
                    break;
                }
            }
            if (next < node->count) {
                // Push the parent first so it is revisited after this child.
                status = func_00541D78(tree, node);
                if (status) return status;
                status = func_00541D78(tree, node->children[next]);
                if (status) return status;
            } else if (next == node->count) {
                // Keep only the released address to locate the next sibling.
                func_00542310(tree, node);
                previous = node;
            } else {
                return 0;
            }
        } while (node);
    }
    status = 0;
    return status;
}
