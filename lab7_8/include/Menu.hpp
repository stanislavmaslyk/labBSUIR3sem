#pragma once

#include "Database.hpp"
#include <cstddef>

// Меню и файловые операции. Действия с контейнерами — в App.cpp.
void printStartMenu();
void printMainMenu();
void printContainerMenu(const char* typeName, size_t count);
void printStlTypeMenu();
void printStlStackMenu(const char* typeName, size_t count);
void printExitMenu();
void printDatabaseInfo(const Database& db);

// Выбор источника данных при запуске. false — пользователь выбрал выход.
bool chooseStartSource(Database& db);

// Сохранение при выходе. true — можно завершать программу.
bool askExitAndSave(const Database& db);

// Сохранить/загрузить всю базу (имя файла запрашивается у пользователя).
bool saveAllInteractive(const Database& db, bool binary);
bool loadAllInteractive(Database& db, bool binary);

// Сохранить/загрузить один контейнер. Определения — в Menu.cpp,
// для четырёх типов сделаны явные инстанцирования.
template <typename T>
void saveContainerInteractive(const Container<T>& container, bool binary);

template <typename T>
void loadContainerInteractive(Container<T>& container, bool binary);

extern template void saveContainerInteractive<Human>(const Container<Human>&, bool);
extern template void saveContainerInteractive<Entrepreneur>(const Container<Entrepreneur>&, bool);
extern template void saveContainerInteractive<Turist>(const Container<Turist>&, bool);
extern template void saveContainerInteractive<Chelnok>(const Container<Chelnok>&, bool);

extern template void loadContainerInteractive<Human>(Container<Human>&, bool);
extern template void loadContainerInteractive<Entrepreneur>(Container<Entrepreneur>&, bool);
extern template void loadContainerInteractive<Turist>(Container<Turist>&, bool);
extern template void loadContainerInteractive<Chelnok>(Container<Chelnok>&, bool);
