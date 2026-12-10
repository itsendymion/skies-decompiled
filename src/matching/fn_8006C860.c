typedef signed int s32;

extern void block_fill_bytes(char *dst, s32 value, s32 count);
extern void fn_8025F0B0(char *dst, const char *src);
extern s32 file_exists_on_disc(char *path);

/* Concatenates lhs and rhs into a 256-byte path and passes it to the path
   lookup file_exists_on_disc, discarding the result. */
void battle_path_join_and_validate(const char *lhs, const char *rhs) {
    char path[0x100];

    block_fill_bytes(path, 0, 0xFF);
    /* strcat; no length check. */
    fn_8025F0B0(path, lhs);
    fn_8025F0B0(path, rhs);
    file_exists_on_disc(path);
}
