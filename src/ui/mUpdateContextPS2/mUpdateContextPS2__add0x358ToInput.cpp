struct Obj { char pad[0x358]; char unk358; };

extern "C" void *mUpdateContextPS2__add0x358ToInput(Obj *arg0) {
    return &arg0->unk358;
}
