extern void* shop_screen_task;
extern unsigned char inventory_spare_count(int id);

void shop_store_item_free_count(int id) {
    unsigned char value = inventory_spare_count(id);
    void* nested = *(void**)((unsigned char*)shop_screen_task + 0x24);
    *((unsigned char*)nested + 9) = value;
}
