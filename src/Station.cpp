#include "Station.h"
#include <stdexcept>
#include <algorithm>

Station::Station(int maxModules) : maxModules_(maxModules) {
    if (maxModules_ <= 0) throw std::invalid_argument("Max modules must be positive");
}

Station::Station(const Station& other) : maxModules_(other.maxModules_) {
    for (const auto& module : other.modules_) {
        modules_.push_back(module->clone());
    }
}

Station& Station::operator=(const Station& other) {
    if (this != &other) {
        Station tmp(other);
        std::swap(maxModules_, tmp.maxModules_);
        modules_.swap(tmp.modules_);
    }
    return *this;
}

void Station::addModule(std::unique_ptr<Module> module) {
    if (static_cast<int>(modules_.size()) >= maxModules_) {
        throw std::length_error("Station module limit reached");
    }
    module->setPosition(static_cast<int>(modules_.size()));
    modules_.push_back(std::move(module));
}

void Station::removeById(int id) {
    auto it = std::find_if(modules_.begin(), modules_.end(), [id](const auto& m) { return m->getId() == id; });
    if (it != modules_.end()) {
        modules_.erase(it);
        updatePositions();
    }
}

Module& Station::findById(int id) {
    for (auto& m : modules_) {
        if (m->getId() == id) return *m;
    }
    throw std::out_of_range("Module not found");
}

void Station::markForRemoval(int id) {
    pendingRemovals_.push_back(id);
}

void Station::processPendingRemovals() {
    for (int id : pendingRemovals_) {
        removeById(id);
    }
    pendingRemovals_.clear();
}

int Station::size() const { return static_cast<int>(modules_.size()); }

void Station::updatePositions() {
    int pos = 0;
    for (auto& m : modules_) {
        m->setPosition(pos++);
    }
}

Station::Iterator::Iterator(inner_iterator it) : it_(it) {}
Station::Iterator::reference Station::Iterator::operator*() const { return **it_; }
Station::Iterator::pointer Station::Iterator::operator->() const { return it_->get(); }
Station::Iterator& Station::Iterator::operator++() { ++it_; return *this; }
bool Station::Iterator::operator==(const Iterator& other) const { return it_ == other.it_; }
bool Station::Iterator::operator!=(const Iterator& other) const { return it_ != other.it_; }

Station::Iterator Station::begin() { return Iterator(modules_.begin()); }
Station::Iterator Station::end() { return Iterator(modules_.end()); }