struct Unk64 {
    short unk0;
    short pad2;
    int unk4;
};

struct Node {
    int unk0;
    char pad[0x60];
    Unk64 *unk64;
};

extern char RacePhotoMode__tf[];
extern char RacePS2Base__tf[];

extern Node **media__readWordAt0xD4Via0x10(void);
extern int __dynamic_cast_2(int, void *, int, void *, void *, void *);

int func_001BD3C8(void)
{
    Node **temp_v0;
    Node *temp_v1;
    int var_v1;
    int var_v0;

    temp_v0 = media__readWordAt0xD4Via0x10();
    var_v1 = 0;
    if (temp_v0 != 0) {
        temp_v1 = *temp_v0;
        if (temp_v1 != 0) {
            Unk64 *u = temp_v1->unk64;
            var_v0 = __dynamic_cast_2(u->unk4, RacePhotoMode__tf, 0,
                                    (char *)temp_v1 + u->unk0,
                                    RacePS2Base__tf, temp_v1);
        } else {
            var_v0 = 0;
        }
        var_v1 = var_v0;
    }
    return var_v1;
}
