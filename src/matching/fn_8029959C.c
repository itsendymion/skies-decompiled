typedef struct {
    unsigned char pad[0x1C];
    void *field_1C;
} Unk8029959C;

extern int texture_heap;
extern void heap_free(int heap_index, void *ptr);

int render_texture_free_image(Unk8029959C *arg0) {
    Unk8029959C *obj = arg0;

    heap_free(texture_heap, obj->field_1C);
    return 0;
}
