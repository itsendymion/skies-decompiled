typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ScriptCameraPathFreePair {
    void *first;
    void *second;
} ScriptCameraPathFreePair;

typedef struct ScriptCameraPathFreeObject {
    u32 count;
    void *field_04;
    void *field_08;
    void **field_0C;
    ScriptCameraPathFreePair *field_10;
    void **field_14;
    ScriptCameraPathFreePair *field_18;
    void *field_1C;
} ScriptCameraPathFreeObject;

extern u8 field_script_state[];
extern void arena_free_list0(void *resource);

void script_camera_path_free(void)
{
    ScriptCameraPathFreeObject *object =
        *(ScriptCameraPathFreeObject **)(field_script_state + 0x1914);
    u32 index;

    if (object != 0) {
        if (object->field_0C[0] != 0) {
            arena_free_list0(object->field_0C[0]);
            object->field_0C[0] = 0;
        }
        if (object->field_14[0] != 0) {
            arena_free_list0(object->field_14[0]);
            object->field_14[0] = 0;
        }

        for (index = 0; index < object->count - 1; index++) {
            if (object->field_0C[index + 1] != 0) {
                arena_free_list0(object->field_0C[index + 1]);
                object->field_0C[index + 1] = 0;
            }
            if (object->field_14[index + 1] != 0) {
                arena_free_list0(object->field_14[index + 1]);
                object->field_14[index + 1] = 0;
            }
            if (object->field_10[index].first != 0) {
                arena_free_list0(object->field_10[index].first);
                object->field_10[index].first = 0;
            }
            if (object->field_10[index].second != 0) {
                arena_free_list0(object->field_10[index].second);
                object->field_10[index].second = 0;
            }
            if (object->field_18[index].first != 0) {
                arena_free_list0(object->field_18[index].first);
                object->field_18[index].first = 0;
            }
            if (object->field_18[index].second != 0) {
                arena_free_list0(object->field_18[index].second);
                object->field_18[index].second = 0;
            }
        }

        if (object->field_1C != 0) {
            arena_free_list0(object->field_1C);
            object->field_1C = 0;
        }
        if (object->field_0C != 0) {
            arena_free_list0(object->field_0C);
            object->field_0C = 0;
        }
        if (object->field_14 != 0) {
            arena_free_list0(object->field_14);
            object->field_14 = 0;
        }
        if (object->field_10 != 0) {
            arena_free_list0(object->field_10);
            object->field_10 = 0;
        }
        if (object->field_18 != 0) {
            arena_free_list0(object->field_18);
            object->field_18 = 0;
        }
        if (object->field_08 != 0) {
            arena_free_list0(object->field_08);
            object->field_08 = 0;
        }
        if (*(ScriptCameraPathFreeObject **)(field_script_state + 0x1914) != 0) {
            arena_free_list0(*(ScriptCameraPathFreeObject **)(field_script_state + 0x1914));
            *(ScriptCameraPathFreeObject **)(field_script_state + 0x1914) = 0;
        }
        *(s32 *)(field_script_state + 0x15CC) = 0;
    }
}
