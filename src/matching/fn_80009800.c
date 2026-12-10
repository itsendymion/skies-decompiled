typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn80009800Record {
    s16 status;
    u8 pad2[0xA];
    void* value;
} Fn80009800Record;

extern void arena_free_list0_clone(void* value);

/* Frees every record's value (+0xC) up to the negative-status
   terminator, then frees the record array. */
void battle_resource_free_table(Fn80009800Record* record) {
    Fn80009800Record* current = record;

    for (;;) {
        if (current->status < 0) {
            break;
        }
        if (current->value != 0) {
            arena_free_list0_clone(current->value);
        }
        current++;
    }

    arena_free_list0_clone(record);
}
