#include "types.h"

extern s32 RigidBodyManager__carCollision_;

extern "C" void runtime__writeWordAtRigidBodyManager__carCollision(s32 arg0) {
    RigidBodyManager__carCollision_ = arg0;
}
