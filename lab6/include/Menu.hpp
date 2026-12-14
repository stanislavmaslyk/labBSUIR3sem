#pragma once

#include "Database.hpp"
#include <cstddef>

// Вспомогательные функции меню и файловых операций.
// Основные действия с очередями выполняются в App.cpp, где наглядно
// используются перегруженные операторы >>, <<, [] и ==.
void printStartMenu();
void printMainMenu();
void printQueueMenu(const char* typeName, size_t count);
void printExitMenu();
void printDatabaseInfo(const Database& db);

// Выбор источника данных при запуске. false — пользователь выбрал выход.
bool chooseStartSource(Database& db);

// Сохранение при выходе. true — можно завершать программу.
bool askExitAndSave(const Database& db);

// Сохранить/загрузить всю базу (имя файла запрашивается у пользователя).
bool saveAllInteractive(const Database& db, bool binary);
bool loadAllInteractive(Database& db, bool binary);

// Сохранить/загрузить одну очередь. Определения — в Menu.cpp,
// для четырёх типов сделаны явные инстанцирования.
template <typename T>
void saveQueueInteractive(const Deque<T>& queue, bool binary);

template <typename T>
void loadQueueInteractive(Deque<T>& queue, bool binary);

extern template void saveQueueInteractive<Human>(const Deque<Human>&, bool);
extern template void saveQueueInteractive<Entrepreneur>(const Deque<Entrepreneur>&, bool);
extern template void saveQueueInteractive<Turist>(const Deque<Turist>&, bool);
extern template void saveQueueInteractive<Chelnok>(const Deque<Chelnok>&, bool);

extern template void loadQueueInteractive<Human>(Deque<Human>&, bool);
extern template void loadQueueInteractive<Entrepreneur>(Deque<Entrepreneur>&, bool);
extern template void loadQueueInteractive<Turist>(Deque<Turist>&, bool);
extern template void loadQueueInteractive<Chelnok>(Deque<Chelnok>&, bool);
