typedef int s32;

typedef struct Fn8006D8DCNode {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct Fn8006D8DCNode *next;
} Fn8006D8DCNode;

extern Fn8006D8DCNode *battle_mld_references;
/* "Error: bFreeMldFileId MINUS" */
extern char battle_mld_release_error[];

void debug_print_compiled_out(char *, ...);

/* Drops one reference to MLD file id `count`; reports an underflow with
   "Error: bFreeMldFileId MINUS". */
void battle_mld_file_id_release(s32 count) {
    Fn8006D8DCNode *node = battle_mld_references;

    if (node == 0) {
        return;
    }

    for (;;) {
        if (node->count == count) {
            node->pending -= 1;
            if (node->pending < 0) {
                debug_print_compiled_out(battle_mld_release_error);
            }
            return;
        }

        if (node->next == 0) {
            return;
        }
        node = node->next;
    }
}
