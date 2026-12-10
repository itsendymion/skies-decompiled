typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct MemberData {
    u8 pad_00[0x10];
    u32 *list_10;
} MemberData;

typedef struct Member {
    u8 pad_000[0x1C8];
    MemberData *data_1C8;
} Member;

typedef struct Record {
    u8 pad_00[0x24];
    Member *member_24;
} Record;

typedef struct Resolved {
    u8 pad_000[0x26C];
    u8 active_26C;
} Resolved;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern Record *field_index_spawned_object(u16 identifier);
extern Resolved *actor_find_by_id(unsigned int identifier);
extern s32 script_task_queue_tag0d(u32 identifier);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *block);
extern void *memcpy(void *dst, const void *src, unsigned long n);

static inline Member *record_member(Record *record)
{
    Member *member;

    member = record->member_24;
    return member;
}

static inline u32 *member_list(Member *member)
{
    return member->data_1C8->list_10;
}

static inline u32 list_size(u32 *list)
{
    u32 size;

    size = list[0] * sizeof(u32);
    return size;
}

static inline void activate_members(u32 *copy, s32 count)
{
    s32 k;
    u16 member_identifier;
    u32 *p;
    Resolved *resolved;

    p = copy + 1;
    for (k = 1; k < count - 1; k += 2) {
        member_identifier = *p;
        if (member_identifier != 0) {
            resolved = actor_find_by_id(member_identifier);
            if (resolved != 0 && resolved->active_26C == 1) {
                script_task_queue_tag0d(member_identifier);
            }
        }
        p += 2;
    }
}

s32 script_cmd_activate_members(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)state->cursor;
        s32 identifier;
        Record *record;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            identifier = 0x7FFFFFFF;
        } else {
            identifier = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        record = field_index_spawned_object((u16)identifier);
        if (record != 0) {
            Member *member;
            s32 count;
            u32 size;
            u32 *copy;
            u32 *list;
            s32 i;
            s32 j;

            member = record_member(record);
            list = member_list(member);
            count = list[0];
            size = list_size(list);
            copy = arena_allocate_counted_list0(1, size);
            memcpy(copy, member_list(member) + 1, size);
            for (i = 1; i < count - 1; i += 2) {
                for (j = i + 2; j < count - 1; j += 2) {
                    if (copy[i] == copy[j]) {
                        copy[j] = 0;
                    }
                }
            }
            activate_members(copy, count);
            if (copy != 0) {
                arena_free_list0(copy);
            }
        }
    }
    return 0;
}
