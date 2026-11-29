#pragma once

#include "Container.h"

// Базовый класс одно- и двунаправленного списка
class GroupList : public Container {
  public:
    GroupList(MemoryManager &mem) : Container(mem) {}
};
