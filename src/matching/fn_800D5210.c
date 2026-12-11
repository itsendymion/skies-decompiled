typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ObjectCommandsDispatchEntry {
    s16 key_00;
    s16 variant_02;
    s32 (*handler_04)(void *owner, void *object, s16 *payload, s32 variant);
} ObjectCommandsDispatchEntry;

typedef struct ObjectCommandsDispatchRecord {
    u32 count_00;
    char pad_04[0x20];
    s16 commands_24[1];
} ObjectCommandsDispatchRecord;

typedef struct ObjectCommandsDispatchItem {
    char pad_00[0x10];
    ObjectCommandsDispatchRecord *record_10;
} ObjectCommandsDispatchItem;

typedef struct ObjectCommandsDispatchObject {
    char pad_00[0x1C8];
    ObjectCommandsDispatchItem *item_1C8;
} ObjectCommandsDispatchObject;

typedef struct ObjectCommandsDispatchOwner {
    char pad_00[0x24];
    ObjectCommandsDispatchObject *object_24;
} ObjectCommandsDispatchOwner;

static inline s16 *fn_800D5210_next(s16 *cursor, s32 remaining)
{
    s16 *next = 0;

    if (cursor != 0 && cursor[1] != 0 && (s16)remaining > cursor[0] + 1) {
        next = cursor + (cursor[0] + 1) * 2;
    }
    return next;
}

s32 object_commands_dispatch(ObjectCommandsDispatchOwner *owner, ObjectCommandsDispatchEntry *table, s32 count)
{
    ObjectCommandsDispatchObject *object = owner->object_24;
    s32 result = 0;
    s16 *cursor;
    s32 remaining;
    s16 variant;
    s32 i;
    ObjectCommandsDispatchEntry *entry;
    s16 key;

    if (object == 0 || count <= 0) {
        return 0;
    }
    if (object->item_1C8 != 0) {
        ObjectCommandsDispatchRecord *record = object->item_1C8->record_10;

        if (record->count_00 > 8) {
            remaining = record->count_00 - 8;
            cursor = record->commands_24;
            do {
                key = cursor[1];
                if (key == 0) {
                    break;
                }
                variant = cursor[0];
                result = 0;
                i = count;
                entry = table;
                do {
                    if (key == entry->key_00) {
                        if (entry->variant_02 < 0 || variant == entry->variant_02) {
                            if (entry->handler_04 != 0) {
                                result = entry->handler_04(owner, object, cursor + 2, variant);
                            } else {
                                result = 1;
                            }
                        }
                        break;
                    }
                    i--;
                    entry++;
                } while (i > 0);
                cursor = fn_800D5210_next(cursor, remaining);
                remaining -= variant + 1;
                if (remaining <= 0) {
                    break;
                }
            } while (result != 0);
        }
    }
    return result;
}
