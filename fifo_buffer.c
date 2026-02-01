#include "fifo_buffer.h"
#include <string.h>

RingBuffer ring_buffer_init(void *buffer_memory, size_t max_items, size_t element_size) {
    RingBuffer rb;
    memset(&rb, 0, sizeof(rb));
    
    rb.buffer = (uint8_t *)buffer_memory;
    rb.max_items = max_items;
    rb.element_size = element_size;
    
    return rb;
}

int ring_buffer_push(RingBuffer *rb, const void *item) {
    uint8_t *dst = rb->buffer + (rb->head * rb->element_size);
    memcpy(dst, item, rb->element_size);

    rb->head++;
    if (rb->head == rb->max_items) {
        rb->head = 0;
    }

    if (rb->count == rb->max_items) {
        rb->tail++;
        if (rb->tail == rb->max_items) {
            rb->tail = 0;
        }
    } else {
        rb->count++;
    }

    return 1;
}

int ring_buffer_pop(RingBuffer *rb, void *dest) {
    if (rb->count == 0) {
        return 0;
    }

    uint8_t *src = rb->buffer + (rb->tail * rb->element_size);
    memcpy(dest, src, rb->element_size);

    rb->tail++;
    if (rb->tail == rb->max_items) {
        rb->tail = 0;
    }

    rb->count--;
    return 1;
}

size_t ring_buffer_size(const RingBuffer *rb) {
    return rb->count;
}

void ring_buffer_iterate_begin(RingBuffer *rb) {
    rb->back_iterator_left = rb->count;

    if (rb->count > 0) {
        if (rb->head == 0) {
            rb->back_iterator_index = rb->max_items - 1;
        } else {
            rb->back_iterator_index = rb->head - 1;
        }
    } else {
        rb->back_iterator_index = 0;
    }
}

int ring_buffer_iterate_next(RingBuffer *rb, void *dest) {
    if (rb->back_iterator_left == 0) {
        return 0;
    }

    uint8_t *src = rb->buffer + (rb->back_iterator_index * rb->element_size);
    if (dest) {
        memcpy(dest, src, rb->element_size);
    }

    if (rb->back_iterator_index == 0) {
        rb->back_iterator_index = rb->max_items - 1;
    } else {
        rb->back_iterator_index--;
    }

    rb->back_iterator_left--;
    return 1;
}
