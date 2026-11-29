#pragma once

#include "GroupContainer.h"

// Абстрактная ассоциативная таблица
class AbstractTable : public GroupContainer {
  public:
    explicit AbstractTable(MemoryManager &mem) : GroupContainer(mem) {}

    virtual ~AbstractTable() = default;

    // Добавляет элемент с ключом key, 0 при успехе, 1 при ошибке
    virtual int insertByKey(void *key, size_t keySize, void *elem, size_t elemSize) = 0;

    // Удаляет элемент с ключом key
    virtual void removeByKey(void *key, size_t keySize) = 0;

    // Итератор на элемент с ключом key или nullptr
    virtual Iterator *findByKey(void *key, size_t keySize) = 0;

    // Элемент с ключом key
    virtual void *at(void *key, size_t keySize, size_t &valueSize) = 0;

    // Хеш-функция
    virtual size_t hash_function(void *key, size_t keySize) = 0;
};
