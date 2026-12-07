/**
 * Dynamicly resizing array to store contiguous values of the same byte size
 */
#include <stdlib.h>
#include <string.h>

typedef struct {
    int element_size;
    int size;
    int length;
    void* data;
} Vector;

int vector_realloc(Vector* this){
    void* old_data = this->data;
    this->data = realloc(this->data, this->length * 2 * this->element_size);
    if (this->data == NULL){
        this->data = old_data;
        return -1;
    }
    this->length = this->length * 2 + 1;
    return 0;
}

Vector* vector_init(Vector* this, int element_size){
    void* data = calloc(11, element_size);
    if (!data){
        return NULL;
    }
    Vector v = {
        .element_size = element_size,
        .size = 0,
        .length = 11,
        .data = data,
    };
    *this = v;
    return this;
}

void vector_kill(Vector* this){
    free(this->data);
}

int vector_insert(Vector* this, void* data, int index){
    if (index < 0 || index > this->size){
        return -1;
    }
    if (this->size == this->length){
        if (vector_realloc(this)) return -1;
    }

    void *dest = (char*)this->data + ((index + 1) * this->element_size);
    void *src  = (char*)this->data + (index * this->element_size);
    size_t bytes_to_move = (this->size - index) * this->element_size;

    memmove(dest, src, bytes_to_move);
    memcpy(src, data, this->element_size);
    this->size++;
    return 0;
}

int vector_add(Vector* this, void* data){
    if (this->size == this->length){
        if (vector_realloc(this)) return -1;
    }

    void *target = (char*)this->data + (this->element_size * this->size);
    memcpy(target, data, this->element_size);
    this->size++;
    return 0;
}

void* vector_get(Vector* this, int index){
    if (index < 0 || index >= this->size){
        return NULL;
    }

    return (void*) ((char*)this->data + (index * this->element_size));
}

int vector_remove(Vector* this, int index){
    if (index < 0 || index >= this->size){
        return -1;
    }

    if (index < this->size - 1){
        void *dest = (char*)this->data + (index * this->element_size);
        void *src  = (char*)this->data + ((index + 1) * this->element_size);
        size_t bytes_to_move = (this->size - index - 1) * this->element_size;

        memmove(dest, src, bytes_to_move);
    }
    this->size--;
    return 0;
}

void* vector_pop(Vector* this){
    void* data = vector_get(this, this->size - 1);
    void* popped = malloc(this->element_size);
    memcpy(popped, data, this->element_size);
    this->size--;
    return popped;
}

void* vector_peek(Vector* this){
    return vector_get(this, this->size - 1);
}