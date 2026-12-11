typedef struct SyncSequenceDestroyObj {
    char pad0[0x19];
    unsigned char state;
} SyncSequenceDestroyObj;

extern SyncSequenceDestroyObj *field_index_spawned_object(unsigned int id);
extern void sync_sequence_task(SyncSequenceDestroyObj *obj);

/* Tears down the sequence object with id `id` by running sync_sequence_task in
 * state 4; returns 0 when no object has that id. */
int sync_sequence_destroy(unsigned int id) {
    SyncSequenceDestroyObj *obj = field_index_spawned_object((unsigned short)id);

    if (obj == 0) {
        return 0;
    }

    obj->state = 4;
    sync_sequence_task(obj);
    return 1;
}
