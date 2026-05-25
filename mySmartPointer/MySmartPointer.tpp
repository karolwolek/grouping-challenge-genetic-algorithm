//
// Created by Karol Laptop on 09.12.2024.
//

#ifndef CMYSMARTPOINTER_TPP
#define CMYSMARTPOINTER_TPP

#include "MySmartPointer.h"

template<typename T>
template<typename U>
MySmartPointer<T>::MySmartPointer(const MySmartPointer<U> &other) noexcept {
    mpPointer = other.mpPointer;
    mpCounter = other.mpCounter;
    if (mpCounter) {
        mpCounter->add();
    }
}

template <typename T>
MySmartPointer<T>::MySmartPointer(T* pcPointer)
    : mpPointer(pcPointer), mpCounter(mpPointer ? new CRefCounter : nullptr) {}

template <typename T>
MySmartPointer<T>::MySmartPointer(const MySmartPointer &other)
    : mpPointer(other.mpPointer), mpCounter(other.mpCounter) {
    if(mpCounter) {
        mpCounter->add();
    }
}

template<typename T>
MySmartPointer<T>::MySmartPointer(MySmartPointer &&other) noexcept
    : mpPointer(other.mpPointer), mpCounter(other.mpCounter) {
    other.mpPointer = nullptr;
    other.mpCounter = nullptr;
}

template <typename T>
MySmartPointer<T>::~MySmartPointer() {
    if (mpCounter && mpCounter->dec() == 0) {
        delete mpPointer;
        delete mpCounter;
    }
}

template<typename T>
MySmartPointer<T> MySmartPointer<T>::makeMySmartPointer(const T& object) {
    return MySmartPointer<T>(new T(object));
}


template<typename T>
T *MySmartPointer<T>::getRaw() {
    return mpPointer;
}

template <typename T>
MySmartPointer<T> & MySmartPointer<T>::operator=(const MySmartPointer& other) {
    if(&other != this) {
        if(mpCounter && mpCounter->dec() == 0) {
            delete mpPointer;
            delete mpCounter;
        }
        mpPointer = other.mpPointer;
        mpCounter = other.mpCounter;
        if (mpCounter) {
            mpCounter->add();
        }
    }
    return *this;
}

template<typename T>
MySmartPointer<T> &MySmartPointer<T>::operator=(MySmartPointer &&other) noexcept {
    if(&other != this) {
        if(mpCounter && mpCounter->dec() == 0) {
            delete mpPointer;
            delete mpCounter;
        }
        mpPointer = other.mpPointer;
        mpCounter = other.mpCounter;
        other.mpPointer = nullptr;
        other.mpCounter = nullptr;
    }
    return *this;
}

template <typename T>
T& MySmartPointer<T>::operator*() {
    return *mpPointer;
}

template<typename T>
const T &MySmartPointer<T>::operator*() const {
    return *mpPointer;
}

template <typename T>
T* MySmartPointer<T>::operator->() {
    return mpPointer;
}
#endif // CMYSMARTPOINTER_TPP