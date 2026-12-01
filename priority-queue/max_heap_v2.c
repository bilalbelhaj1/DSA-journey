#include <stdio.h>
#include <stdlib.h>

typedef struct MaxHeap {
    int* data;
    int size;
    int capacity;
} MaxHeap;

int isEmpty(MaxHeap* heap);
int isFull(MaxHeap* heap);

int parent(int index);
int leftChild(int index);
int rightChild(int index);

void swap(int* a, int* b);

void initHeap(MaxHeap* heap, int capacity);

void insert(MaxHeap* heap, int value);

int peek(MaxHeap* heap);

int extractMax(MaxHeap* heap);

void siftUp(MaxHeap* heap, int index);

void siftDown(MaxHeap* heap, int index);

void buildHeap(MaxHeap* heap);

void heapSort(MaxHeap* heap);

void printHeap(MaxHeap* heap);

void freeHeap(MaxHeap* heap);

int main() {
    MaxHeap heap;
    initHeap(&heap, 10);
    heap.size = 6;
    heap.data[0] = 23;
    heap.data[1] = 89;
    heap.data[2] = 12;
    heap.data[3] = 0;
    heap.data[4] = 122;
    heap.data[5] = 66;

    buildHeap(&heap);
    heapSort(&heap);
    printHeap(&heap);
    printf("\n");
    return 0;
}

int isEmpty(MaxHeap* heap) {
    return heap->size == 0;
}
int isFull(MaxHeap* heap) {
    return heap->size == heap->capacity;
}

int parent(int index) {
    return (index - 1 ) / 2;
}
int leftChild(int index) {
    return index * 2 + 1;
}
int rightChild(int index) {
    return  index * 2 + 2;
}

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void initHeap(MaxHeap* heap, int capacity) {
    heap->size = 0;
    heap->capacity = 0;
    heap->data = NULL;

    if (capacity <= 0) return;

    heap->data = malloc(capacity * sizeof *heap->data);

    if (heap->data != NULL) {
        heap->capacity = capacity;
    }
}

void insert(MaxHeap* heap, int value) {
    if (isFull(heap)) {
        printf("heap is full\n");
        return;
    }
    heap->data[heap->size++] = value;
    siftUp(heap, heap->size-1);
}


int peek(MaxHeap* heap) {
    if (isEmpty(heap)) {
        printf("Heap is empty\n");
        return -1;
    }
    return heap->data[0];
}

int extractMax(MaxHeap* heap) {
    if(isEmpty(heap)) {
        printf("the heap is empty\n");
        return -1;
    }
    int max = heap->data[0];
    heap->data[0] = heap->data[--heap->size];
    siftDown(heap,0);
    return max;
}

void siftUp(MaxHeap* heap, int index) {
    if (index < 1) return;
    int parent_index = parent(index);
    if (heap->data[parent_index] < heap->data[index]) {
        swap(&heap->data[parent_index], &heap->data[index]);
        siftUp(heap, parent_index);
    }
}

void siftDown(MaxHeap* heap, int index) {
    int max_index = index;
    int left_index = leftChild(index);
    int right_index = rightChild(index);

    if (left_index < heap->size && heap->data[left_index] > heap->data[max_index]) {
        max_index = left_index;
    }
    if (right_index < heap->size && heap->data[right_index] > heap->data[max_index]) {
        max_index = right_index;
    }

    if (max_index != index) {
        swap(&heap->data[max_index], &heap->data[index]);
        siftDown(heap, max_index);
    }

}

void buildHeap(MaxHeap* heap) {
    for (int i = heap->size / 2 - 1; i >= 0; i--) {
        siftDown(heap, i);
    }
}

void printHeap(MaxHeap* heap) {
    for (int i = 0; i < heap->size ; i++) {
        printf("%d ", heap->data[i]);
    }
}

void heapSort(MaxHeap* heap) {
    int original_size = heap->size;
    int max;
    while (heap->size > 0)
    {
        max = extractMax(heap);
        heap->data[heap->size] = max;
    }

    heap->size = original_size;
    
}

void freeHeap(MaxHeap* heap) {
    free(heap->data);

    heap->data = NULL;
    heap->size = 0;
    heap->capacity = 0;
}