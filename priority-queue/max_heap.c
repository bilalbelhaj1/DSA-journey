#include <stdio.h>
#include <stdlib.h>

#define MAX 122

typedef struct max_heap
{
    int size;
    int data[MAX];
} max_heap;


void shiftUp(max_heap* heap, int i);
void shiftDown(max_heap* heap, int i);
void insert(max_heap* heap, int value);
int getMax(max_heap* heap);
int extractMax(max_heap* heap);
void heap_sort(max_heap* heap);
void printHeap(max_heap* heap);

int main() {
    max_heap heap;
    heap.size = 0;
    insert(&heap, 29);
    insert(&heap, 20);
    insert(&heap, 16);
    insert(&heap, 10);
    insert(&heap, 18);
    insert(&heap, 15);
    printf("initial heap: ");
    printHeap(&heap);

    printf("The max value in the heap: %d\n", getMax(&heap));
    extractMax(&heap);

    printf("the heap after removing the max: ");
    printHeap(&heap);
    printf("inserting 66: ");
    insert(&heap, 66);
    printHeap(&heap);
    printf("\n");

    heap_sort(&heap);
    printf("after applying heap sort: ");
    printHeap(&heap);
    printf("\n");
    return 0;
}

void shiftUp(max_heap* heap, int i) {
    if (heap->size <= 1) return;
    int parent_index = (i-1) / 2;
    int tmp;
    if (heap->data[i] > heap->data[parent_index]) {
        tmp = heap->data[i];
        heap->data[i] = heap->data[parent_index];
        heap->data[parent_index] = tmp;
        shiftUp(heap, parent_index);
    }
}

void shiftDown(max_heap* heap, int i) {
    int max_index = i;
    int tmp;
    int left_index = i*2 + 1;
    int right_index = i*2 + 2;

    if (left_index < heap->size && heap->data[left_index] > heap->data[max_index]) {
        max_index = left_index;
    }

    if (right_index < heap->size && heap->data[right_index] > heap->data[max_index]) {
        max_index = right_index;
    }

    if (max_index != i) {
        tmp = heap->data[i];
        heap->data[i] = heap->data[max_index];
        heap->data[max_index] = tmp;
        shiftDown(heap, max_index);
    }
}
void insert(max_heap* heap, int value) {
    if (heap->size >= MAX -1) {
        printf("The heap is already full\n");
        return;
    }

    heap->data[heap->size++] = value;
    shiftUp(heap, heap->size-1);
}
int getMax(max_heap* heap) {
    if (heap->size == 0) {
        printf("the heap is empty\n");
        return -1;
    }
    return heap->data[0];
}
int extractMax(max_heap* heap) {
    if (heap->size == 0) {
        printf("the heap is empty\n");
        return -1;
    }
    heap->size--;
    int max = heap->data[0];
    heap->data[0] = heap->data[heap->size];
    shiftDown(heap, 0);
    return max;
}

void heap_sort(max_heap* heap) {
    int original_size = heap->size;
    while (heap->size > 0)
    {
        int max = extractMax(heap);
        heap->data[heap->size] = max;
    }
    heap->size = original_size;
    
}

void printHeap(max_heap* heap) {
    if (heap->size == 0) {
        printf("Heap is empty\n");
    } else {
        for (int i = 0; i < heap->size; i++) {
            printf("%d ", heap->data[i]);
        }
        printf("\n");
    }
}
