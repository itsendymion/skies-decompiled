typedef signed int s32;
typedef unsigned short u16;

typedef struct LightAreaMarkTargetsObject {
    char pad_00[0x34];
    void *target_34;
} LightAreaMarkTargetsObject;

typedef struct LightAreaMarkTargetsNode {
    char pad_00[0x04];
    LightAreaMarkTargetsObject *object_04;
    char pad_08[0x28];
    struct LightAreaMarkTargetsNode *next_30;
} LightAreaMarkTargetsNode;

extern s32 field_data_registry_count;
extern LightAreaMarkTargetsNode *field_data_registry;
extern char light_area_mark_targets_message[];

extern LightAreaMarkTargetsObject *field_record_find_id(LightAreaMarkTargetsObject *object, u16 index);
extern LightAreaMarkTargetsObject *field_record_find_key(LightAreaMarkTargetsObject *object, u16 index);
extern void debug_print_compiled_out(const char *format, ...);

void light_area_mark_targets(void *target, LightAreaMarkTargetsObject *self, s32 *list)
{
    LightAreaMarkTargetsNode *node;
    s32 count;
    s32 index;
    LightAreaMarkTargetsObject *candidate;
    s32 *cursor;
    LightAreaMarkTargetsObject *found = 0;
    LightAreaMarkTargetsObject *object;

    if (list == 0) {
        return;
    }
    if ((count = *list) > 0) {
        cursor = list + 1;
        do {
            index = *cursor;
            if (index >= 0) {
                object = field_record_find_id(self, (u16)index);
                if (object != 0) {
                    object->target_34 = target;
                } else {
                    debug_print_compiled_out(light_area_mark_targets_message, index);
                }
            } else {
                if (found != 0) {
                    object = field_record_find_key(found, (u16)index);
                } else {
                    object = 0;
                }
                if (object == 0) {
                    if (field_data_registry_count > 0) {
                        if (found == 0) {
                            node = field_data_registry;
                            while (node != 0 && object == 0) {
                                candidate = node->object_04;
                                if (candidate != 0 && self != candidate) {
                                    object = field_record_find_key(candidate, (u16)index);
                                }
                                node = node->next_30;
                            }
                        } else {
                            node = field_data_registry;
                            while (node != 0 && object == 0) {
                                candidate = node->object_04;
                                if (candidate != 0 && self != candidate && found != candidate) {
                                    object = field_record_find_key(candidate, (u16)index);
                                }
                                node = node->next_30;
                            }
                        }
                        if (object != 0) {
                            object->target_34 = target;
                            found = candidate;
                        }
                    }
                } else {
                    object->target_34 = target;
                }
            }
            cursor++;
        } while (--count > 0);
    }
}
