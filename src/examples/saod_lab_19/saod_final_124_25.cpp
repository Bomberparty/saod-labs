#include <iostream>
#include "queue.h"

using namespace std;

int main() {
    Queue queue;

    Push(&queue, 'A');
    Push(&queue, 'B');
    Push(&queue, 'C');

    cout << "Pop elements: ";
    while (!IsEmpty(&queue)) {
        cout << queue.GetFirst() << " ";
        
    }

    return 0;
}


