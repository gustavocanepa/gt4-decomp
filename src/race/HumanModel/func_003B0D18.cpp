/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

/* Looks up the parts of a human model in its ModelSet2: the shared float pair (key 0x800001),
 * the "SKINNING" mesh range, and the bone matrix and mesh range of each of the 20 bones. The one
 * attachment named in D_006219C0 hangs from bone 14; it is disabled (start = -1, bone 0) when the
 * model has no such bone. */

struct ModelSet2;
struct Matrix { f32 m[4][4]; };
struct Node { s32 f0; f32 f4; f32 f8; };
struct Entry { const char *name; int index; };
struct Bone { Matrix matrix; u32 index; };
struct Range { s16 start; s16 count; };
struct Attachment { s16 start; s16 count; s32 bone; Matrix matrix; };
struct HumanModel {
    ModelSet2 *model;
    char pad4[0x6B4 - 4];
    s32 hasAttachment;
    s32 hasSkin;
    s32 f6BC;
    Attachment attachments[1];
    f32 f708;
    f32 f70C;
    Range parts[20];
    Range skin;
    Bone *bones[20];
};

extern const char *D_006219C0[];
extern "C" const char *func_0041B3D0(u32);
extern "C" Entry *ModelSet2__searchModelName(ModelSet2 *self, const char *name, int *count);
extern "C" Bone *func_00454970(ModelSet2 *self, const char *name);
extern "C" Node *func_00454B08(ModelSet2 *self, unsigned key);

extern "C" void func_003B0D18(HumanModel *self) {
    int count;
    int i;
    Node *n = func_00454B08(self->model, 0x800001);
    if (n) {
        self->f708 = n->f4;
        self->f70C = n->f8;
    }
    Entry *e = ModelSet2__searchModelName(self->model, "SKINNING", &count);
    self->hasSkin = 0;
    if (e) {
        self->skin.start = e->index;
        self->skin.count = count;
        if (self->skin.count > 0)
            self->hasSkin = 1;
    }
    for (i = 0; i < 20; i++) {
        const char *name = func_0041B3D0(i);
        self->bones[i] = func_00454970(self->model, name);
        if (self->bones[i] && self->bones[i]->index >= 20)
            self->bones[i] = 0;
        e = ModelSet2__searchModelName(self->model, name, &count);
        if (e) {
            self->parts[i].start = e->index;
            self->parts[i].count = count;
        }
    }
    self->hasAttachment = 0;
    for (i = 0; i < 1; i++) {
        e = ModelSet2__searchModelName(self->model, D_006219C0[i], &count);
        if (e) {
            self->attachments[i].start = e->index;
            self->attachments[i].count = count;
        } else {
            self->attachments[i].start = -1;
            self->attachments[i].count = -1;
        }
        int bone = -1;
        if (i == 0)
            bone = 14;
        if (bone >= 0 && self->bones[bone]) {
            self->hasAttachment = 1;
            self->attachments[i].bone = self->bones[bone]->index;
        } else {
            self->attachments[i].start = -1;
            self->attachments[i].bone = 0;
        }
    }
}
