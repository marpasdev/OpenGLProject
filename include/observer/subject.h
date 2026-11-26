/**
 * @file subject.h
 *
 * @brief Declaration of the Subject class representing the subject in the observer pattern.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#ifndef SUBJECT_H
#define SUBJECT_H

#include "observer/observer.h"

#include <vector>

class Subject {
    std::vector<Observer*> observers;

public:

    void attach(Observer* observer);
    
    void detach(Observer* observer);

    void notifyAll();
};

#endif // SUBJECT_H