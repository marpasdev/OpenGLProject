/**
 * @file subject.cpp
 *
 * @brief Represents the subject in the observer pattern.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include "observer/subject.h"

#include <algorithm>

void Subject::attach(Observer* observer) {
    observers.push_back(observer);
}

void Subject::detach(Observer* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Subject::notifyAll() {
    for (const auto& ob : observers) {
        ob->notify();
    }
}
