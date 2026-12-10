typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

/* One ground record of a loaded collision block. links_08 is a count-prefixed
   list: word 0 is the link count, the following words are record ids. */
typedef struct GroundRecord80224040 {
    u32 id_00;
    s32 number_04;
    u32 *links_08;
    u8 pad_0C[0xC];
    void **data_18;
    u8 pad_1C[0x4C];
} GroundRecord80224040;

typedef struct GroundBlock80224040 {
    s32 count_00;
    GroundRecord80224040 *records_04;
} GroundBlock80224040;

/* The link spec read by ground_resource_set_links. */
typedef struct GroundSpec80224040 {
    u16 number_00;
    s16 link_count_02;
    u16 links_04[16];
} GroundSpec80224040;

extern char lbl_802D95D4[]; /* "False GrdLink (%d:%d)" */
extern char lbl_802D9608[]; /* "Ground(%d) Link Max 16" */

extern s16 ground_pool_register(s32 pool, GroundBlock80224040 *block);
extern void *ground_resource_set_links(s32 pool, GroundSpec80224040 *spec);
extern void debug_print_compiled_out(char *format, ...);

/* Looks a record up by id: ids are normally their own index, otherwise the
   whole table is scanned. Ids at or beyond the record count are never found. */
static inline GroundRecord80224040 *find_record(GroundBlock80224040 *block, u32 id)
{
    GroundRecord80224040 *records;
    s32 count;

    if (block->count_00 > id) {
        records = block->records_04;
        if (id != records[id].id_00) {
            for (count = block->count_00; count > 0; count--) {
                if (id == records->id_00) {
                    return records;
                }
                records++;
            }
        } else {
            records += id;
            return records;
        }
    }
    return 0;
}

s16 ground_links_wire(s32 pool, GroundBlock80224040 *block)
{
    GroundRecord80224040 *record;
    u32 *links;
    u32 id;
    u32 *ids;
    s16 result;
    s32 i;
    s32 j;
    GroundSpec80224040 spec;
    GroundRecord80224040 *records;

    result = ground_pool_register(pool, block);
    records = block->records_04;
    if (result >= 0) {
        record = records;
        for (i = 0; i < block->count_00; record++, i++) {
            links = record->links_08;
            if (links[0] == 0 || *record->data_18 == 0) {
                continue;
            }
            spec.number_00 = record->number_04;
            spec.link_count_02 = links[0];
            if (spec.link_count_02 > 16) {
                debug_print_compiled_out(lbl_802D9608, (u16)record->number_04);
            }
            ids = &links[1];
            j = 0;
            do {
                GroundRecord80224040 *target;

                id = *ids;
                target = find_record(block, id);
                if (target != 0) {
                    spec.links_04[j] = target->number_04;
                } else {
                    debug_print_compiled_out(lbl_802D95D4, spec.number_00, id & 0x7FFFFFFF);
                    spec.link_count_02 = j;
                    break;
                }
                ids++;
                j++;
            } while (j < (s32)links[0]);
            ground_resource_set_links(pool, &spec);
        }
    }
    return result;
}
