#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200

/* Patient Structure */
struct Patient {
    char name[50];
    int age;
    int severity;
    int arrival_time;
};

/* Max Heap Priority Queue */
struct Patient heap[MAX];
int size = 0;
int global_time = 0;

/* Swap Function */
void swap(struct Patient *a, struct Patient *b) {
    struct Patient temp = *a;
    *a = *b;
    *b = temp;
}

/* Priority Rule:
   1. Higher severity first
   2. If same severity → earlier arrival first
*/
int higherPriority(struct Patient a, struct Patient b) {
    if (a.severity > b.severity)
        return 1;
    if (a.severity == b.severity && a.arrival_time < b.arrival_time)
        return 1;
    return 0;
}

/* Insert into Max Heap */
void insert(struct Patient p) {
    if (size >= MAX) {
        printf("Heap Overflow!\n");
        return;
    }

    int i = size++;
    heap[i] = p;

    while (i != 0 && higherPriority(heap[i], heap[(i - 1) / 2])) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/* Heapify Function */
void heapify(int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && higherPriority(heap[left], heap[largest]))
        largest = left;

    if (right < size && higherPriority(heap[right], heap[largest]))
        largest = right;

    if (largest != i) {
        swap(&heap[i], &heap[largest]);
        heapify(largest);
    }
}

/* Extract Highest Priority Patient */
struct Patient extractMax() {
    struct Patient max = heap[0];
    heap[0] = heap[--size];
    heapify(0);
    return max;
}

/* Display Waiting List */
void displayWaitingList() {
    if (size == 0) {
        printf("\nNo patients in waiting list.\n");
        return;
    }

    printf("\n--- Waiting List (Beds Not Available) ---\n");

    struct Patient tempHeap[MAX];
    int tempSize = size;

    for (int i = 0; i < size; i++)
        tempHeap[i] = heap[i];

    while (size > 0) {
        struct Patient p = extractMax();
        printf("Name: %s | Age: %d | Severity: %d\n",
               p.name, p.age, p.severity);
    }

    /* Restore Heap */
    for (int i = 0; i < tempSize; i++)
        heap[i] = tempHeap[i];

    size = tempSize;
}

int main() {
    int beds;
    int totalPatients;

    printf("Enter total available beds: ");
    scanf("%d", &beds);

    printf("Enter number of incoming patients: ");
    scanf("%d", &totalPatients);

    /* Input Patients */
    for (int i = 0; i < totalPatients; i++) {
        struct Patient p;

        printf("\nEnter details for Patient %d\n", i + 1);

        printf("Name: ");
        scanf("%s", p.name);

        printf("Age: ");
        scanf("%d", &p.age);

        printf("Severity (1-10): ");
        scanf("%d", &p.severity);

        p.arrival_time = global_time++;
        insert(p);
    }

    printf("\n--- Bed Allocation Started ---\n");

    int allocated = 0;

    /* Allocate Beds Based on Priority */
    while (size > 0 && beds > 0) {
        struct Patient p = extractMax();

        printf("Bed Allocated -> Name: %s | Age: %d | Severity: %d\n",
               p.name, p.age, p.severity);

        beds--;
        allocated++;
    }

    printf("\nTotal Patients Allocated Beds: %d\n", allocated);

    /* Show Waiting List */
    if (size > 0) {
        displayWaitingList();
    } else {
        printf("\nAll patients received beds.\n");
    }

    return 0;
}