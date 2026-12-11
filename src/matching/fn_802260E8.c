typedef void (*Fn802260E8Callback)(void *);

typedef struct TaskCallCallbackObject {
    Fn802260E8Callback callback;
} TaskCallCallbackObject;

void task_call_callback(TaskCallCallbackObject *object) {
    if (object != 0 && object->callback != 0) {
        object->callback(object);
    }
}
