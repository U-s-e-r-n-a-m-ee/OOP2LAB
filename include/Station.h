#pragma once
#include "Module.h"
#include <list>
#include <memory>
#include <vector>

class Station {
public:
    explicit Station(int maxModules);
    Station(const Station& other);
    Station& operator=(const Station& other);
    ~Station() = default;

    void addModule(std::unique_ptr<Module> module);
    void removeById(int id);
    void moveModule(int fromIndex, int toIndex);
    Module& findById(int id);
    void markForRemoval(int id);
    void processPendingRemovals();
    int size() const;

    class Iterator {
    public:
        using inner_iterator = std::list<std::unique_ptr<Module>>::iterator;
        using iterator_category = std::forward_iterator_tag;
        using value_type = Module;
        using pointer = Module*;
        using reference = Module&;

        Iterator(inner_iterator it);
        reference operator*() const;
        pointer operator->() const;
        Iterator& operator++();
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        inner_iterator it_;
    };

    Iterator begin();
    Iterator end();

private:
    int maxModules_;
    std::list<std::unique_ptr<Module>> modules_;
    std::vector<int> pendingRemovals_;
    void updatePositions();
};