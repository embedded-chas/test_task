#include <stdio.h>
#include "fifo_buffer.h"

int main() {
    // Выделяем память под буфер (массив байтов)
    // Допустим, мы хотим хранить 5 чисел типа int
    #define COUNT 5
    int raw_memory[COUNT];

    // Инициализируем структуру управления
    // Передаем нашу память, количество элементов и размер одного элемента
    RingBuffer rb = ring_buffer_init(raw_memory, COUNT, sizeof(int));
    
    printf("Буфер инициализирован.\nМаксимальное кол-во элементов: %zu, Размер одного элемента: %zu\n", 
           rb.max_items, rb.element_size);

    // Добавляем данные (Push)
    // Попробуем добавить 7 элементов в буфер размером 5, чтобы проверить перезапись
    for (int i = 0; i < 7; i++) {
        int val = i * 10;
        printf("Добавление значения: %d... ", val);
        
        if (ring_buffer_push(&rb, &val)) {
            printf("Успешно.\n");
        } else {
            printf("Ошибка.\n");
        }
    }

    // Проверяем внутреннее состояние (для отладки)
    printf("\nВнутреннее состояние:\n");
    printf("Количество: %zu\n", rb.count);
    printf("Голова (Head): %zu\n", rb.head);
    printf("Хвост (Tail): %zu\n", rb.tail);

    // Итерация без удаления (LIFO)
    printf("\nИтерация с последнего добавленного элемента:\n");
    ring_buffer_iterate_begin(&rb);
    
    int iter_val;
    while(ring_buffer_iterate_next(&rb, &iter_val)) {
        printf("Просмотрено: %d\n", iter_val);
    }

    // Извлекаем данные (Pop)
    printf("\nИзвлечение значений:\n");
    int out_val;
    while(ring_buffer_pop(&rb, &out_val)) {
        printf("Извлечено: %d\n", out_val);
    }
    
    printf("Финальное количество: %zu\n", rb.count);

    return 0;
}
