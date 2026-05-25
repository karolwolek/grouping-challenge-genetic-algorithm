//
// Created by Karol Laptop on 13.01.2025.
//

#ifndef CMYSMARTPOINTER_H
#define CMYSMARTPOINTER_H

class CRefCounter {
public:
    CRefCounter() : mCount(1) {};
    int add() { return ++mCount; }
    int dec() { return --mCount; }
    int get() const { return mCount; }

private:
    int mCount;
};

template <typename T>
class MySmartPointer {
public:

    template <typename U>
    explicit MySmartPointer(const MySmartPointer<U>& other) noexcept;

    explicit MySmartPointer(T* pcPointer);
    MySmartPointer(const MySmartPointer &other);
    MySmartPointer(MySmartPointer &&other) noexcept;
    ~MySmartPointer();

    T* getRaw();

    static MySmartPointer makeMySmartPointer(const T &object);

    MySmartPointer& operator=(const MySmartPointer &other);
    MySmartPointer& operator=(MySmartPointer &&other) noexcept;
    T& operator*();
    const T& operator*() const;
    T* operator->();

private:
    T* mpPointer;
    CRefCounter* mpCounter;

    template <typename U>
    friend class MySmartPointer;
};

namespace my {
    template< class T, class... Args>
    static MySmartPointer<T> makeSmartPtr(Args&&... args) {
        return MySmartPointer<T>(new T(std::forward<Args>(args)...));
    }
}

#include "MySmartPointer.tpp"

#endif //CMYSMARTPOINTER_H
