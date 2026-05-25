//
// Created by Karol Laptop on 25.01.2025.
//

#include "IdPool.h"

IdPool::IdPool(const int size) : top(size - 1) {
    for(int i = 0; i < size; ++i) {
        pool.emplace_back(size - i - 1); // Initialize pool with IDs SIZE to 1
    }
}

IdPool::IdPool(const IdPool &other) = default;

IdPool::IdPool(IdPool &&other) noexcept : pool(std::move(other.pool)), top(other.top) {
    other.top = -1;
}

IdPool& IdPool::operator=(const IdPool &other) {
    if(&other != this) {
        top = other.top;
        pool = other.pool;
    }
    return *this;
}

IdPool& IdPool::operator=(IdPool &&other) noexcept {
    if(&other != this) {
        top = other.top;
        pool = std::move(other.pool);

        other.top = -1;
    }
    return *this;
}


int IdPool::get() {
    if(top < 0) {
        return INVALID_ID_RETRIEVAL;
    }
    return pool[top--];
}

bool IdPool::insert(const int id) {
    if( static_cast<int>(pool.size()) <= top ) {
        return false;
    }
    pool[++top] = id;
    return true;
}
























