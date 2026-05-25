//
// Created by Karol Laptop on 13.01.2025.
//

#ifndef CMYUNIQUESMARTPOINTER_TPP
#define CMYUNIQUESMARTPOINTER_TPP

template<typename T>
MyUniqueSmartPointer<T>::MyUniqueSmartPointer(T *pcPointer) : mpPointer(pcPointer) {}

template<typename T>
MyUniqueSmartPointer<T>::MyUniqueSmartPointer(MyUniqueSmartPointer &&other) noexcept
    : mpPointer(other.mpPointer) {
    other.mpPointer = nullptr;
}

template<typename T>
MyUniqueSmartPointer<T>::~MyUniqueSmartPointer() {
    delete mpPointer;
}

template<typename T>
MyUniqueSmartPointer<T> &MyUniqueSmartPointer<T>::operator=(MyUniqueSmartPointer &&other) noexcept {
    if(!mpPointer) {
        delete mpPointer;
    }
    mpPointer = other.mpPointer;
    other.mpPointer = nullptr;
    return *this;
}

template<typename T>
T *MyUniqueSmartPointer<T>::get() {
    return mpPointer;
}

template<typename T>
T &MyUniqueSmartPointer<T>::operator*() {
    return *mpPointer;
}

template<typename T>
T *MyUniqueSmartPointer<T>::operator->() {
    return mpPointer;
}








#endif //CMYUNIQUESMARTPOINTER_TPP
