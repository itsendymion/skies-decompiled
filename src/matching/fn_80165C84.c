typedef unsigned int u32;

typedef struct SplinePathFreeObject SplinePathFreeObject;

struct SplinePathFreeObject {
    u32 count;
    void *field_04;
    void *field_08;
    void **field_0C;
    void **field_10;
};

extern void arena_free_list0(void *resource);

void spline_path_free(SplinePathFreeObject *object)
{
    u32 index;

    if (object != 0) {
        if (object->count != 0) {
            if (object->field_0C[0] != 0) {
                arena_free_list0(object->field_0C[0]);
                object->field_0C[0] = 0;
            }

            for (index = 0; index < object->count - 1; index++) {
                if (object->field_0C[index + 1] != 0) {
                    arena_free_list0(object->field_0C[index + 1]);
                    object->field_0C[index + 1] = 0;
                }
                if (object->field_10[index * 2] != 0) {
                    arena_free_list0(object->field_10[index * 2]);
                    object->field_10[index * 2] = 0;
                }
                if (object->field_10[index * 2 + 1] != 0) {
                    arena_free_list0(object->field_10[index * 2 + 1]);
                    object->field_10[index * 2 + 1] = 0;
                }
            }

            if (object->field_0C != 0) {
                arena_free_list0(object->field_0C);
                object->field_0C = 0;
            }
            if (object->field_10 != 0) {
                arena_free_list0(object->field_10);
                object->field_10 = 0;
            }
            if (object->field_08 != 0) {
                arena_free_list0(object->field_08);
                object->field_08 = 0;
            }
        }

        if (object != 0) {
            arena_free_list0(object);
        }
    }
}
