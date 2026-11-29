#pragma once

#include "GroupList.h"

// Абстрактный однонаправленный список
class AbstractList : public GroupList {
  public:
    explicit AbstractList(MemoryManager &mem) : GroupList(mem) {}

    virtual ~AbstractList() = default;

    // Добавляет элемент в начало, 0 при успехе, 1 при ошибке
    virtual int push_front(void *elem, size_t elemSize) = 0;

    // Удаляет первый элемент
    virtual void pop_front() = 0;

    // Указатель на первый элемент, его размер кладется в size
    virtual void *front(size_t &size) = 0;

    // Добавляет элемент в позицию iter, 0 при успехе, 1 при ошибке
    virtual int insert(Iterator *iter, void *elem, size_t elemSize) = 0;
};
