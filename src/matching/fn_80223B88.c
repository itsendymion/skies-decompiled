typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundPoolRegisterCollisionObject {
    u32 tag_00;
    u32 index_04;
    u8 pad_08[8];
    u8 data_10[1];
} GroundPoolRegisterCollisionObject;

typedef struct GroundPoolRegisterObjectList {
    u32 count;
    GroundPoolRegisterCollisionObject *objects[1];
} GroundPoolRegisterObjectList;

typedef struct GroundPoolRegisterInputRecord {
    u8 pad_00[4];
    u32 selector_04;
    u8 pad_08[0x10];
    GroundPoolRegisterObjectList *list_18;
    u8 pad_1C[0x28];
    f32 position_44[3];
    f32 angle_50[3];
    f32 extent_5C[3];
} GroundPoolRegisterInputRecord;

typedef struct GroundPoolRegisterInput {
    s32 count;
    GroundPoolRegisterInputRecord *records;
} GroundPoolRegisterInput;

typedef struct GroundPoolRegisterEntry {
    void *data_00;
    s16 kind_04;
    s16 index_06;
} GroundPoolRegisterEntry;

typedef struct GroundPoolRegisterResource {
    s32 index_00;
    s16 first_04;
    s16 field_06;
    GroundPoolRegisterEntry *entries_08;
    s32 field_0C;
    f32 value_10;
    s32 field_14;
    f32 value_18;
    f32 *position_1C;
    f32 *extent_20;
    s32 *angle_24;
    f32 *vector_28;
    s32 *vector_2C;
    f32 position_30[3];
    f32 extent_3C[3];
    s32 angle_48[3];
    f32 vector_54[3];
    s32 vector_60[3];
    s16 links_6C[0x10];
    s16 link_count_8C;
    u16 selector_8E;
} GroundPoolRegisterResource;

typedef struct GroundPoolRegisterPoolEntry {
    GroundPoolRegisterResource *resources_00;
    GroundPoolRegisterEntry *allocation_04;
    u16 selector_08;
    s16 count_0A;
    s16 entry_count_0C;
    s16 field_0E;
} GroundPoolRegisterPoolEntry;

extern s16 collision_pools_registered;
extern s16 collision_pool_count;
extern GroundPoolRegisterPoolEntry *collision_pool_table;
extern const f32 lbl_8034C5A8;
extern const f32 lbl_8034C5AC;
extern const char ground_pool_register_message[];

extern void *model_file_chunk_word4(GroundPoolRegisterCollisionObject *object);
extern s32 model_file_chunk_kind(GroundPoolRegisterCollisionObject *object);
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_tracked(u32 size);
extern void arena_free_list0_clone(void *memory);
extern s32 collision_chunk_listed_earlier(GroundPoolRegisterInputRecord *records, GroundPoolRegisterCollisionObject *object,
                       s32 record_count, s32 object_count);

static inline s16 register_pool(GroundPoolRegisterPoolEntry *registration)
{
    s32 first_empty;
    GroundPoolRegisterPoolEntry *entry;
    s32 i;
    first_empty = -1;
    entry = collision_pool_table;
    for (i = 0; i < collision_pool_count; entry++, i++) {
        if (entry->resources_00 != 0) {
            if (registration->selector_08 == entry->selector_08) {
                break;
            }
        } else if (first_empty < 0) {
            first_empty = i;
        }
    }
    if (first_empty != -1) {
        collision_pool_table[first_empty] = *registration;
        collision_pools_registered++;
    }
    return first_empty;
}

static inline void *allocate_records(s16 unique, s32 other, s16 rows)
{
    u32 size;
    size = unique * sizeof(GroundPoolRegisterEntry);
    size += other * 0x1Cu;
    size += rows * sizeof(GroundPoolRegisterResource);
    return arena_allocate_tracked(size);
}

static inline void fill_pool(GroundPoolRegisterPoolEntry *pool, u32 selector, GroundPoolRegisterInput *input,
                             GroundPoolRegisterInputRecord *base, GroundPoolRegisterEntry *allocation, s16 rows, s16 unique,
                             s32 other)
{
    GroundPoolRegisterResource *output;
    s32 nonnull;
    s32 j;
    s32 i;
    s16 index;
    GroundPoolRegisterEntry *cursor;
    GroundPoolRegisterEntry *scratch;
    GroundPoolRegisterInputRecord *record;
    GroundPoolRegisterCollisionObject **object;
    GroundPoolRegisterObjectList *list;
    s32 type;
    output = (GroundPoolRegisterResource *)((u8 *)&allocation[unique] + other * 0x1C);
    pool->count_0A = rows;
    pool->allocation_04 = allocation;
    pool->resources_00 = output;
    pool->entry_count_0C = unique;
    pool->field_0E = 0;
    index = 0;
    pool->selector_08 = selector;
    record = base;
    for (i = 0, scratch = allocation; i < input->count; record++, i++) {
        list = record->list_18;
        if (list->count != 0) {
            nonnull = 0;
            cursor = scratch;
            for (j = 0, object = list->objects; j < (s32)list->count; object++, j++) {
                if (*object != 0) {
                    nonnull++;
                    if (model_file_chunk_word4(*object) == (void *)-1) {
                        GroundPoolRegisterCollisionObject *current;
                        s16 kind;
                        type = model_file_chunk_kind(*object);
                        current = *object;
                        current->index_04 = 0x80000000 | index;
                        cursor->data_00 = current->data_10;
                        cursor->index_06 = index;
                        kind = 1;
                        if ((s16)type == 5) {
                            kind = 2;
                        }
                        cursor->kind_04 = kind;
                        cursor++;
                        scratch++;
                        index++;
                    }
                }
            }
            if (nonnull != 0) {
                u16 first = (u32)model_file_chunk_word4(list->objects[0]);
                output->first_04 = first;
                output->index_00 = (s16)first;
                output->field_06 = 0;
                output->field_14 = 0;
                output->field_0C = 0;
                output->value_18 = lbl_8034C5A8;
                output->value_10 = lbl_8034C5A8;
                output->entries_08 = &allocation[output->first_04];
                output->position_1C = output->position_30;
                output->extent_20 = output->extent_3C;
                output->angle_24 = output->angle_48;
                output->vector_28 = output->vector_54;
                output->vector_2C = output->vector_60;
                output->position_30[0] = record->position_44[0];
                output->position_30[1] = record->position_44[1];
                output->position_30[2] = record->position_44[2];
                output->extent_3C[0] = record->extent_5C[0];
                output->extent_3C[1] = record->extent_5C[1];
                output->extent_3C[2] = record->extent_5C[2];
                output->angle_48[0] = (s32)(lbl_8034C5AC * record->angle_50[0]);
                output->angle_48[1] = (s32)(lbl_8034C5AC * record->angle_50[1]);
                output->angle_48[2] = (s32)(lbl_8034C5AC * record->angle_50[2]);
                output->vector_2C[0] = output->vector_2C[1] = output->vector_2C[2] = 0;
                output->vector_28[0] = output->vector_28[1] = output->vector_28[2] = lbl_8034C5A8;
                output->selector_8E = record->selector_04;
                output->link_count_8C = 0;
                output++;
            }
        }
    }
}

s16 ground_pool_register(u32 selector, GroundPoolRegisterInput *input)
{
    GroundPoolRegisterPoolEntry registration;
    void *memory;
    s16 type;
    s16 result;
    GroundPoolRegisterEntry *allocation;
    s32 i;
    s32 nonnull_count;
    GroundPoolRegisterObjectList *list;
    GroundPoolRegisterCollisionObject **object;
    s32 j;
    s32 special_count;
    GroundPoolRegisterInputRecord *record;
    GroundPoolRegisterInputRecord *base;
    s16 group_count;
    s16 unique_count;
    group_count = 0;
    unique_count = 0;
    special_count = 0;

    base = input->records;
    record = base;
    for (i = 0; i < input->count; record++, i++) {
        list = record->list_18;
        if (list->count != 0) {
            object = list->objects;
            nonnull_count = 0;
            for (j = 0; j < (s32)list->count; object++, j++) {
                if (*object != 0) {
                    nonnull_count++;
                    if (collision_chunk_listed_earlier(base, *object, i + 1, j) == 0) {
                        unique_count++;
                        type = model_file_chunk_kind(*object);
                        if (type != 5 && type != 7) {
                            debug_print_compiled_out(ground_pool_register_message, base->selector_04, j);
                        } else {
                            special_count++;
                            (*object)->index_04 = 0xFFFFFFFF;
                        }
                    }
                }
            }
            if (nonnull_count != 0) {
                group_count++;
            }
        }
    }
    if (group_count == 0 && unique_count == 0) {
        return -1;
    }
    special_count = unique_count - special_count;
    memory = allocate_records(unique_count, special_count, group_count);
    if (memory == 0) {
        return 0;
    }
    allocation = memory;
    fill_pool(&registration, selector, input, base, allocation, group_count, unique_count, special_count);
    result = register_pool(&registration);
    if (result < 0) {
        arena_free_list0_clone(registration.allocation_04);
    }
    return result;
}
