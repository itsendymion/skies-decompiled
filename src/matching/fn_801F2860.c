typedef signed char s8;

extern char vyse_titles[];
extern s8 party_work_out_vyse_title(void);

/*
 * Returns the 0x22-byte title-name record for the current title rank
 * (party_work_out_vyse_title); the argument is ignored.
 */
char *party_title_name_record(int arg0) {
    return vyse_titles + (party_work_out_vyse_title() * 0x22);
}
