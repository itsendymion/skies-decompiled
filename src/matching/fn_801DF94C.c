typedef signed short s16;

typedef struct VertexSetFreeObject {
    char pad_00[2];
    s16 field_02;
    char pad_04[0x48];
    void *field_4C;
} VertexSetFreeObject;

extern void vertex_set_write_back(void *payload, s16 field);
extern void arena_free_list0_clone(void *object);

void vertex_set_free(VertexSetFreeObject *object) {
    vertex_set_write_back(object->field_4C, object->field_02);
    arena_free_list0_clone(object);
}
