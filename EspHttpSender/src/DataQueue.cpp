#include "DataQueue.h"

DataQueue::DataQueue() {
    // Pre-allocate to prevent frequent reallocations
    queue.reserve(5);
}

void DataQueue::push(String payload) {
    if (queue.size() < maxQueueSize) {
        queue.push_back(payload);
    } else {
        Serial.println("[Queue] Limit reached! Dropping packet to prevent overflow.");
    }
}

String DataQueue::peek() {
    if (!queue.empty()) {
        return queue.front();
    }
    return "";
}

void DataQueue::remove() {
    if (!queue.empty()) {
        queue.erase(queue.begin());
    }
}

bool DataQueue::isEmpty() {
    return queue.empty();
}

size_t DataQueue::size() {
    return queue.size();
}
