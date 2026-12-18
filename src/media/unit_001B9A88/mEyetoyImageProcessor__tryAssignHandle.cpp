struct HandleCastVtable {
    short offsetToTop;
    short pad2;
    int typeInfo;
};

struct HandleCastSource {
    int unk0;
    HandleCastVtable *vtable;
};

extern char mEyetoyImageProcessor__tf[];
extern char RefCounter__tf[];

extern void *__dynamic_cast_2(int, void *, int, void *, void *, void *);
extern void RefCounter__retain(void *);
extern void RefCounter__release(void *);

int mEyetoyImageProcessor__tryAssignHandle(void **destination, HandleCastSource **source)
{
    HandleCastSource *sourceObject;
    void *castObject;
    int assigned;

    castObject = 0;
    sourceObject = *source;
    if (sourceObject != 0) {
        HandleCastVtable *table = sourceObject->vtable;
        castObject = __dynamic_cast_2(table->typeInfo, mEyetoyImageProcessor__tf, 0,
                                (char *)sourceObject + table->offsetToTop,
                                RefCounter__tf, sourceObject);
    }
    if (castObject != 0) {
        RefCounter__retain(castObject);
        if (*destination != 0) {
            RefCounter__release(*destination);
        }
        *destination = castObject;
        assigned = 1;
    } else {
        assigned = 0;
    }
    return assigned;
}
