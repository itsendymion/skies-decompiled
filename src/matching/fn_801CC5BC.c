struct Fn801C6BC8Entry;
extern int loader_start_stepped(struct Fn801C6BC8Entry *entry);

int stepped_loader_state(struct Fn801C6BC8Entry *entry) {
    int state = loader_start_stepped(entry);
    int result;

    if (state == 3) {
        result = 1;
    } else if (state == 4) {
        result = 2;
    } else {
        result = 0;
    }
    return result;
}
