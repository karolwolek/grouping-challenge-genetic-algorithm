//
// Created by Karol Laptop on 25.01.2025.
//

#ifndef IDPOOL_H
#define IDPOOL_H
#include <vector>



class IdPool {
public:
    explicit IdPool(int size);
    IdPool(const IdPool &other);
    IdPool(IdPool &&other) noexcept;

    ~IdPool() = default;

    IdPool& operator=(const IdPool &other);
    IdPool& operator=(IdPool &&other) noexcept;

    int get();
    bool insert(int id);

private:
    static constexpr int INVALID_ID_RETRIEVAL = -1;
    std::vector<int> pool;
    int top;
};



#endif //IDPOOL_H
