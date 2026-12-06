#include "db/skeleton.h"

typedef struct {
    f32 position[3];
    s16 id;
    u8 padE[2];
} DbSkeletonJoint;

typedef struct {
    f32 unk0;
    s16 count;
    u8 pad6[2];
    DbSkeletonJoint joints[1];
} DbSkeleton;

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_clear(f32 vec[3]);

s32 dbskeleton_entrypoint_0(DbSkeleton *arg0) {
    return arg0->count;
}

f32 dbskeleton_entrypoint_1(DbSkeleton *arg0) {
    return arg0->unk0;
}

s32 dbskeleton_entrypoint_2(DbSkeleton *arg0, s32 arg1, f32 arg2[3]) {
    DbSkeletonJoint *joint;

    for (joint = arg0->joints; joint < arg0->count + arg0->joints; joint++) {
        if (arg1 == joint->id) {
            ml_vec3f_copy(arg2, joint->position);
            return 1;
        }
    }
    ml_vec3f_clear(arg2);
    return 0;
}

s32 dbskeleton_entrypoint_3(DbSkeleton *arg0, s32 arg1) {
    DbSkeletonJoint *joint;
    DbSkeletonJoint *start;

    start = arg0->joints;
    for (joint = start; joint < start + arg0->count; joint++) {
        if (arg1 == joint->id) {
            return 1;
        }
    }
    return 0;
}

s32 dbskeleton_entrypoint_4(DbSkeleton *arg0, s32 arg1) {
    return arg0->joints[arg1].id;
}
