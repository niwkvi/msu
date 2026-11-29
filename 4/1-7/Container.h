#pragma once

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include "MemoryManager.h"

using namespace std;

// Базовый класс всех контейнеров
class Container {
  protected:
    MemoryManager &_memory;

  public:
    virtual ~Container() = default;

    // Базовое исключение контейнера
    struct Error {
        char msg[256];
        Error(const char *err_msg) { strcpy(msg, err_msg); }
    };

    class Iterator {
      public:
        virtual ~Iterator() = default;

        // Указатель на текущий элемент, его размер кладется в size
        // NULL, если итератор вышел за пределы контейнера
        virtual void *getElement(size_t &size) = 0;

        // Есть ли следующий элемент
        virtual bool hasNext() = 0;

        // Переходит к следующему элементу
        virtual void goToNext() = 0;

        // Равны ли итераторы
        virtual bool equals(Iterator *right) = 0;
    };

    explicit Container(MemoryManager &mem) : _memory(mem) {}

    // Число элементов
    virtual int size() = 0;

    // Наибольшая вместимость в байтах
    virtual size_t max_bytes() = 0;

    // Новый итератор на первый найденный элемент или nullptr, удаляет вызывающий через delete
    virtual Iterator *find(void *elem, size_t size) = 0;

    // Новый итератор на первый элемент или nullptr, удаляет вызывающий через delete
    virtual Iterator *newIterator() = 0;

    // Удаляет элемент под iter, после этого iter указывает на следующий
    virtual void remove(Iterator *iter) = 0;

    // Удаляет все элементы
    virtual void clear() = 0;

    // Пуст ли контейнер
    virtual bool empty() = 0;
};
