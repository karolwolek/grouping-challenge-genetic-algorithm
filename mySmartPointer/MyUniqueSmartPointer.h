//
// Created by Karol Laptop on 13.01.2025.
//

#ifndef CMYUNIQUESMARTPOINTER_H
#define CMYUNIQUESMARTPOINTER_H

template <typename T>
class MyUniqueSmartPointer {
public:
    explicit MyUniqueSmartPointer(T* pcPointer);
    MyUniqueSmartPointer(const MyUniqueSmartPointer &other) = delete;
    MyUniqueSmartPointer(MyUniqueSmartPointer &&other) noexcept;
    ~MyUniqueSmartPointer();

    MyUniqueSmartPointer &operator=(const MyUniqueSmartPointer &other) = delete;
    MyUniqueSmartPointer &operator=(MyUniqueSmartPointer &&other) noexcept;

    T* get();

    T& operator*();
    T* operator->();

private:
    T* mpPointer;
};

#include "MyUniqueSmartPointer.tpp"

#endif //CMYUNIQUESMARTPOINTER_H
