#ifndef DATA_QUEUE_H
#define DATA_QUEUE_H

#include <Arduino.h>
#include <vector>

class DataQueue {
private:
    std::vector<String> queue;
    const size_t maxQueueSize = 20; // Bound memory usage

public:
    DataQueue();
    void push(String payload);
    String peek();  // Look at front without removing
    void remove();  // Remove front
    bool isEmpty();
    size_t size();
};

#endif
