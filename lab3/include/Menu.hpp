#pragma once

#include "Database.hpp"

void printMenu();
void showAll(const Database& db);

void editHumanRecord(Human items[], size_t count);
void editEntrepreneurRecord(Entrepreneur items[], size_t count);
void editTouristRecord(Tourist items[], size_t count);
void editChelnokRecord(Chelnok items[], size_t count);
