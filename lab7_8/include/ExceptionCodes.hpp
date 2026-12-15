#pragma once

// Коды: 100-199 — ввод, 200-299 — файлы, 300-399 — контейнер.
// Текстовые расшифровки кодов — describe() в ExceptionCodes.cpp.

namespace ExceptionCodes
{
enum Code
{
    INPUT_READ_ERROR = 101,
    INPUT_NOT_A_NUMBER = 102,
    INPUT_OUT_OF_RANGE = 103,
    INPUT_INVALID_CHARS = 104,
    INPUT_INVALID_DATE_FORMAT = 105,
    INPUT_INVALID_DATE_VALUE = 106,
    INPUT_INVALID_UNN = 107,

    FILE_NOT_FOUND = 201,
    FILE_WRITE_ERROR = 202,
    FILE_INVALID_FORMAT = 203,
    FILE_VERIFY_FAILED = 204, // проверка чтения после записи

    CONTAINER_EMPTY = 301,
    CONTAINER_INDEX_OUT_OF_RANGE = 302,
    CONTAINER_EMPTY_ACCESS = 303
};

// Текстовое пояснение к коду
const char* describe(int code);
}
