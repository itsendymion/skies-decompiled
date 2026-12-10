typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Selected {
    u8 type, field1, field2, field3, field4;
    s8 field5;
    s16 value6;
    u8 field8, field9, unusedA[2];
    s16 valueC;
    u8 unusedE[6];
    s16 value14;
    u8 unused16[2];
} Selected;
typedef struct Entry {
    u8 type, field1, field2, field3, field4, field5, field6, field7;
    s16 value8, valueA;
    s32 valueC;
} Entry;
typedef struct List {
    s16 count, bound;
    u8 unused4[4];
    u32 value8, valueC;
    Entry entries[8];
} List;
typedef struct Record {
    u8 unused0[0xE];
    Selected sides[2];
} Record;
typedef struct State {
    u8 unused0[0x2C];
    Record records[4];
    List first[8], second[8], output;
} State;
extern State *ship_battle_table;
typedef struct Values {
    u8 pad[6];
    s16 total, spent;
} Values;
extern Values *ship_party_record(void);

static inline void copy_entry(Entry *dst, const Entry *src) {
    dst->type = src->type;
    dst->field1 = src->field1;
    dst->field2 = src->field2;
    dst->field3 = src->field3;
    dst->field4 = src->field4;
    dst->field5 = src->field5;
    dst->field6 = src->field6;
    dst->value8 = src->value8;
    dst->field7 = src->field7;
    dst->valueA = src->valueA;
    dst->valueC = src->valueC;
}

void ship_side_entry_list_build(s32 index, s32 mode)
{
    Selected *selected;
    List *dst;
    List *source;
    List *other;
    s32 count;
    s32 i;

    count = 0;
    dst = &ship_battle_table->output;
    if (mode == 0) {
        selected = &ship_battle_table->records[index].sides[0];
        source = &ship_battle_table->first[index];
        other = &ship_battle_table->second[index];
    } else {
        selected = &ship_battle_table->records[index].sides[1];
        source = &ship_battle_table->second[index];
        other = &ship_battle_table->first[index];
    }

    switch ((s8)selected->type) {
    case 0:
        dst->entries[0].type = selected->type;
        count = 1;
        dst->entries[0].field1 = selected->field1;
        dst->entries[0].field2 = selected->field2;
        dst->entries[0].field3 = selected->field3;
        dst->entries[0].field4 = selected->field5;
        dst->entries[0].field5 = selected->value6;
        dst->entries[0].field6 = selected->field9;
        dst->entries[0].value8 = selected->valueC;
        dst->entries[0].valueA = selected->value14;
        dst->entries[0].valueC = 0;
        dst->entries[0].field7 = source->entries[0].field7;
        break;
    case -1:
    case 3:
    case 6:
        dst->entries[0].type = selected->type;
        count = 1;
        dst->entries[0].field1 = selected->field1;
        dst->entries[0].field2 = selected->field2;
        dst->entries[0].field3 = selected->field3;
        dst->entries[0].field4 = selected->field5;
        dst->entries[0].field5 = selected->value6;
        dst->entries[0].field6 = selected->field9;
        dst->entries[0].value8 = selected->valueC;
        dst->entries[0].valueA = selected->value14;
        dst->entries[0].valueC = 0;
        break;
    case 4:
        if (selected->field5 == 2) {
            dst->entries[0].type = selected->type;
            count = 1;
            dst->entries[0].field1 = selected->field1;
            dst->entries[0].field2 = selected->field2;
            dst->entries[0].field3 = selected->field3;
            dst->entries[0].field4 = selected->field5;
            dst->entries[0].field5 = selected->value6;
            dst->entries[0].field6 = selected->field9;
            dst->entries[0].value8 = selected->valueC;
            dst->entries[0].valueA = selected->value14;
            dst->entries[0].valueC = 0;
            dst->entries[0].field7 = 3;
        }
        break;
    case 1:
    case 2:
    case 5:
        break;
    }

    for (i = 0; i < 8; i++) {
        if ((s8)other->entries[i].type != 0) {
            if (i == index) {
                switch ((s8)selected->type) {
                case -1: case 3: case 6: break;
                default:
                    copy_entry(&dst->entries[count], &other->entries[i]);
                    count++;
                    break;
                }
            } else {
                copy_entry(&dst->entries[count], &other->entries[i]);
                count++;
            }
        }
    }

    {
        Values *values = ship_party_record();
        dst->count = count;
        dst->bound = source->bound;
        if (dst->bound > values->total - values->spent) {
            dst->bound = values->total - values->spent;
        }
        dst->value8 = source->value8;
        dst->valueC = other->valueC;
    }
}
