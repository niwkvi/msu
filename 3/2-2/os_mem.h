#ifndef OS_MEM_H
#define OS_MEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>

// Дескриптор блока памяти
struct mem_handle_t {

    // Адрес блока от начала памяти в байтах
    int addr;

    // Размер блока в байтах
    int size;

    mem_handle_t(int addr, int size) : addr(addr), size(size) {}

    bool operator==(const mem_handle_t &other) { return other.addr == addr && other.size == size; }
    bool operator!=(const mem_handle_t &other) { return !operator==(other); }
};

// Менеджер памяти: общий интерфейс для обычных, garbage collection и страничных менеджеров
// <x> в описаниях означает значение x: "load <page_num>" печатается как "load 5"
// Функции возвращают 1 при успехе и 0 при ошибке, если не сказано иное
typedef struct {

    // Создает менеджер. size: размер памяти в байтах, для garbage collection число объектов,
    // для страничных менеджеров размер страницы; num_pages: число физических страниц
    int (*create)(int size, int num_pages);

    // Удаляет менеджер
    int (*destroy)();

    // Выделяет блок из block_size байт, при ошибке возвращает {0, 0}
    // Менеджеры с фиксированным размером блока аргумент не используют
    mem_handle_t (*alloc)(int block_size);

    // Освобождает блок h, стековый менеджер всегда освобождает последний выделенный
    int (*free)(mem_handle_t h);

    // Блок, целиком содержащий регион addr..addr + size, иначе {0, 0}
    mem_handle_t (*get_block)(int addr, int size);

    // Наибольший блок в байтах, который можно выделить сейчас
    int (*get_max_block_size)();

    // Свободная память в байтах
    int (*get_free_space)();

    // Печатает выделенные блоки "<addr> <size>" по возрастанию адресов
    void (*print_blocks)();

    // Сборка мусора (garbage collection)

    // Создает объект с именем до 32 символов, ошибка, если имя занято
    int (*create_object)(const char *name);

    // Удаляет объект и все ссылки из него
    int (*destroy_object)(const char *name);

    // Печатает имена существующих объектов по алфавиту
    void (*print_objects)();

    // Делает объект корневым, корневых может быть несколько
    int (*set_root)(const char *name);

    // Добавляет ссылку из object1 на object2, у объекта не больше 16 ссылок
    int (*link)(const char *object1_name, const char *object2_name);

    // Печатает по алфавиту живые объекты: корневые и достижимые из них по ссылкам
    void (*collect_live_objects)(void);

    // Печатает "<object1_name>,<ref_num>" для ссылок на удаленные объекты, по имени и номеру ссылки
    void (*collect_dead_links)(void);

    // Печатает "<object_name> <link_count>" по алфавиту, учитываются ссылки только из существующих объектов
    void (*print_link_counts)();

    // Страничная память (paging)

    // Сохраняет физическую страницу real_page в бинарный файл page_<virtual_page>
    // Печатает "save_page <real_page> <virtual_page>"
    int (*save_page)(int real_page, int virtual_page);

    // Загружает page_<virtual_page> в физическую страницу real_page, без файла заполняет нулями
    // Печатает "load_page <virtual_page> <real_page>", ошибка при номере страницы вне диапазона
    int (*load_page)(int virtual_page, int real_page);

    // Записывает байт val по виртуальному адресу addr, 2, если страницы нет в памяти
    int (*set_byte)(int addr, char val);

    // Читает байт по виртуальному адресу addr в dst, 2, если страницы нет в памяти
    int (*get_byte)(int addr, char *dst);

    // Номер виртуальной страницы, целиком содержащей блок, иначе -1
    int (*page_num)(mem_handle_t block);

    // Обращение на чтение: печатает "read <addr> <size> <ppa>", где ppa номер физической страницы
    // Данные не копируются, -1, если регион не лежит в одной странице
    int (*read)(int addr, int size);

    // Обращение на запись: печатает "write <addr> <size> <ppa>", остальное как в read
    int (*write)(int addr, int size);

} memory_manager_t;

void setup_memory_manager(memory_manager_t *mm);

#endif
