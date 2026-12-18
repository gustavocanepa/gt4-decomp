/* compiler: ee-gcc2.96-nsa-nogcse */
#include "types.h"

enum { BoneCount = 20, Cranium = 14, ExtraCount = 1 };

struct ModelSet2;
struct ParameterNode {
    u32 flags;
    float values[2];
};

struct ModelName {
    const char *name;
    u16 first;
    u16 unknown;
};

struct BoneBinding {
    char pad[0x40];
    u32 index;
};

struct ModelRange {
    u16 first;
    u16 count;
};

// Partial layout. The model set owns the bindings cached here.
struct HumanModelData {
    char pad[0x6B4 - 4];
    int hasExtraBinding;
    int hasSkinning;
    char pad6BC[4];
    ModelRange extraModels[ExtraCount];
    u32 extraIndices[ExtraCount];
    char pad6C8[0x708 - 0x6C8];
    float parameters[2];
    ModelRange boneModels[BoneCount];
    ModelRange skinning;
    BoneBinding *bindings[BoneCount];
};

struct HumanModel {
    ModelSet2 *models;
    HumanModelData data;
};

extern const char *D_006219C0[];
extern "C" const char *func_0041B3D0(unsigned index);
extern "C" ModelName *ModelSet2__searchModelName(ModelSet2 *, const char *name, int *count);
extern "C" BoneBinding *func_00454970(ModelSet2 *, const char *name);
extern "C" ParameterNode *func_00454B08(ModelSet2 *, unsigned key);

extern "C" void func_003B0D18(HumanModel *self) {
    int count;
    ParameterNode *node = func_00454B08(self->models, 0x800001);
    if (node) {
        self->data.parameters[0] = node->values[0];
        self->data.parameters[1] = node->values[1];
    }

    ModelName *entry = ModelSet2__searchModelName(self->models, "SKINNING", &count);
    self->data.hasSkinning = 0;
    if (entry) {
        self->data.skinning.first = entry->first;
        self->data.skinning.count = count;
        if ((s16)count > 0)
            self->data.hasSkinning = 1;
    }

    int i = 0;
    HumanModelData *data = &self->data;
    for (; i < BoneCount; i++) {
        const char *name = func_0041B3D0(i);
        BoneBinding *binding = func_00454970(self->models, name);
        data->bindings[i] = binding;
        if (binding && binding->index >= BoneCount)
            data->bindings[i] = 0;

        entry = ModelSet2__searchModelName(self->models, name, &count);
        if (entry) {
            self->data.boneModels[i].first = entry->first;
            self->data.boneModels[i].count = count;
        }
    }

    // The sole extra model, CRANIUM2, shares the CRANIUM binding.
    self->data.hasExtraBinding = 0;
    for (i = 0; i < ExtraCount; i++) {
        entry = ModelSet2__searchModelName(self->models, D_006219C0[i], &count);
        if (entry) {
            self->data.extraModels[i].first = entry->first;
            self->data.extraModels[i].count = count;
        } else {
            self->data.extraModels[i].first = -1;
            self->data.extraModels[i].count = -1;
        }

        int bone = -1;
        if (i == 0)
            bone = Cranium;
        if (bone >= 0 && data->bindings[bone]) {
            self->data.hasExtraBinding = 1;
            data->extraIndices[i] = data->bindings[bone]->index;
        } else {
            self->data.extraModels[i].first = -1;
            data->extraIndices[i] = 0;
        }
    }
}
