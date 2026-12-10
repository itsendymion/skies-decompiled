typedef void (*Fn802260E8Callback)(void *);

typedef struct Fn802260E8Object {
    Fn802260E8Callback callback;
} Fn802260E8Object;

void task_call_callback(Fn802260E8Object *object) {
    if (object != 0 && object->callback != 0) {
        object->callback(object);
    }
}
