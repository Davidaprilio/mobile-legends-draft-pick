#include "giliran.h"

void createQueue(QueueGiliran &queue) {
    queue.head = nullptr;
    queue.tail = nullptr;
}

bool isEmptyQueue(QueueGiliran queue) {
    return queue.head == nullptr;
}

adrGiliran allocateGiliran(int number, char tim, string action, string fase) {
    adrGiliran p = new elmGiliran;
    p->info.nomor = number;
    p->info.tim = tim;
    p->info.aksi = action;
    p->info.fase = fase;
    p->next = nullptr;
    return p;
}

void enqueue(QueueGiliran &queue, adrGiliran p) {
    if (isEmptyQueue(queue)) {
        queue.head = p;
        queue.tail = p;
    } else {
        queue.tail->next = p;
        queue.tail = p;
    }
}

void dequeue(QueueGiliran &queue, adrGiliran &p) {
    p = nullptr;
    if (!isEmptyQueue(queue)) {
        p = queue.head;
        queue.head = p->next;
        p->next = nullptr;
        if (queue.head == nullptr) {
            queue.tail = nullptr;
        }
    }
}

adrGiliran front(QueueGiliran queue) {
    return queue.head;
}

int sizeQueue(QueueGiliran queue) {
    int n = 0;
    adrGiliran p = queue.head;
    while (p != nullptr) {
        n++;
        p = p->next;
    }
    return n;
}

void clearQueue(QueueGiliran &queue) {
    adrGiliran p;
    while (!isEmptyQueue(queue)) {
        dequeue(queue, p);
        delete p;
    }
}

void printQueue(QueueGiliran queue) {
    if (isEmptyQueue(queue)) {
        cout << "  (tidak ada giliran tersisa)" << endl;
        return;
    }
    adrGiliran p = queue.head;
    while (p != nullptr) {
        cout << "  " << p->info.nomor << ". [" << p->info.fase << "] Tim "
             << p->info.tim << " - " << p->info.aksi;
        if (p == queue.head) cout << "   <-- giliran sekarang";
        cout << endl;
        p = p->next;
    }
}
