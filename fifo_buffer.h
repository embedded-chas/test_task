#ifndef FIFO_BUFFER_H
#define FIFO_BUFFER_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *buffer;     
    size_t element_size; 
    size_t max_items;    
    
    size_t head;        
    size_t tail;       
    size_t count;        

    size_t back_iterator_index;     
    size_t back_iterator_left;      
} RingBuffer;

RingBuffer ring_buffer_init(void *buffer_memory, size_t max_items, size_t element_size);

int ring_buffer_push(RingBuffer *rb, const void *item);

int ring_buffer_pop(RingBuffer *rb, void *dest);

void ring_buffer_iterate_begin(RingBuffer *rb);

int ring_buffer_iterate_next(RingBuffer *rb, void *dest);

size_t ring_buffer_size(const RingBuffer *rb);

#endif 
