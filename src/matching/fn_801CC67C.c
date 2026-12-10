struct Fn801C63ECOwner;
extern struct Fn801C63ECOwner *loader_open_stepped(const char *path);

struct Fn801C63ECOwner *stepped_loader_open_forward(const char *path) {
    return loader_open_stepped(path);
}
