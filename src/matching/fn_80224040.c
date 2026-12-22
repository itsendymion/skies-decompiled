typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

/* One ground record of a loaded collision block. links_08 is a count-prefixed
   list: word 0 is the link count, the following words are record ids. */
typedef struct GroundLinksWireGroundRecord {
    u32 id_00;
    s32 number_04;
    u32 *links_08;
    u8 pad_0C[0xC];
    void **data_18;
    u8 pad_1C[0x4C];
} GroundLinksWireGroundRecord;

typedef struct GroundLinksWireGroundBlock {
    s32 count_00;
    GroundLinksWireGroundRecord *records_04;
} GroundLinksWireGroundBlock;

/* The link spec read by ground_resource_set_links. */
typedef struct GroundLinksWireGroundSpec {
    u16 number_00;
    s16 link_count_02;
    u16 links_04[16];
} GroundLinksWireGroundSpec;

extern char ground_links_wire_message1[]; /* "False GrdLink (%d:%d)" */
extern char ground_links_wire_message2[]; /* "Ground(%d) Link Max 16" */

extern s16 ground_pool_register(s32 pool, GroundLinksWireGroundBlock *block);
extern void *ground_resource_set_links(s32 pool, GroundLinksWireGroundSpec *spec);
extern void debug_print_compiled_out(char *format, ...);

/* Looks a record up by id: ids are normally their own index, otherwise the
   whole table is scanned. Ids at or beyond the record count are never found. */
static inline GroundLinksWireGroundRecord *find_record(GroundLinksWireGroundBlock *block, u32 id)
{
    GroundLinksWireGroundRecord *records;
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

s16 ground_links_wire(s32 pool, GroundLinksWireGroundBlock *block)
{
    GroundLinksWireGroundRecord *record;
    u32 *links;
    u32 id;
    u32 *ids;
    s16 result;
    s32 i;
    s32 j;
    GroundLinksWireGroundSpec spec;
    GroundLinksWireGroundRecord *records;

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
                debug_print_compiled_out(ground_links_wire_message2, (u16)record->number_04);
            }
            ids = &links[1];
            j = 0;
            do {
                GroundLinksWireGroundRecord *target;

                id = *ids;
                target = find_record(block, id);
                if (target != 0) {
                    spec.links_04[j] = target->number_04;
                } else {
                    debug_print_compiled_out(ground_links_wire_message1, spec.number_00, id & 0x7FFFFFFF);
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
