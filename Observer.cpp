#include "Observer.h"
#include <algorithm>

void IObservable::subscribe(IObserver* observer) {
    if (observer && std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void IObservable::unsubscribe(IObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}

void IObservable::clearObservers() {
    observers_.clear();
}

void IObservable::notify(const UnitEvent& event) {
    auto snapshot = observers_;
    for (IObserver* obs : snapshot) {
        if (obs) obs->onUnitEvent(event);
    }
}
