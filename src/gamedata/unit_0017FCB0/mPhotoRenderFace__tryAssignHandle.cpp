/* Checked downcast of a reference-counted handle to mPhotoRenderFace (inferred from the __tf type-info arguments: this is the shape of GCC 2.96's
 * dynamic_cast call). On success the new reference is added (RefCounter__retain) and the previous one released (RefCounter__release,
 * inferred from the increment-before-replace order) and 1 is returned; otherwise the destination is left untouched and 0 is returned. */
struct Unk64 {
    short unk0;
    short pad2;
    int unk4;
};

struct NodeB {
    int unk0;
    Unk64 *unk64;
};

extern char mPhotoRenderFace__tf[];
extern char RefCounter__tf[];

extern void *__dynamic_cast_2(int, void *, int, void *, void *, void *);
extern void RefCounter__retain(void *);
extern void RefCounter__release(void *);

int mPhotoRenderFace__tryAssignHandle(void **dest, NodeB **source)
{
    NodeB *node;
    void *casted;
    int succeeded;

    casted = 0;
    node = *source;
    if (node != 0) {
        Unk64 *u = node->unk64;
        casted = __dynamic_cast_2(u->unk4, mPhotoRenderFace__tf, 0,
                                (char *)node + u->unk0,
                                RefCounter__tf, node);
    }
    if (casted != 0) {
        RefCounter__retain(casted);
        if (*dest != 0) {
            RefCounter__release(*dest);
        }
        *dest = casted;
        succeeded = 1;
    } else {
        succeeded = 0;
    }
    return succeeded;
}
