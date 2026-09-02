#include "headers.h"


Delivery::Delivery(int dest, const string& prio) {
    destination = dest;
    priority = prio;
    priorityValue = calculatePriorityValue(prio);
    completed = false;
}


int Delivery::calculatePriorityValue(
    const string& priority
) {
    if (priority == "high")
        return 3;

    if (priority == "medium")
        return 2;

    if (priority == "low")
        return 1;

    return 0;
}


int Delivery::getDestination() const {
    return destination;
}


string Delivery::getPriority() const {
    return priority;
}


int Delivery::getPriorityValue() const {
    return priorityValue;
}


bool Delivery::isCompleted() const {
    return completed;
}


void Delivery::markCompleted() {
    completed = true;
}