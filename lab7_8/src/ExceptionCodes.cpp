#include "ExceptionCodes.hpp"

// --- Справочник кодов исключений ---
namespace ExceptionCodes
{
const char* describe(int code)
{
    switch (code)
    {
    case INPUT_READ_ERROR: return "пустой ввод или ошибка чтения строки";
    case INPUT_NOT_A_NUMBER: return "строка не является корректным числом";
    case INPUT_OUT_OF_RANGE: return "число вне допустимого диапазона";
    case INPUT_INVALID_CHARS: return "недопустимые символы в текстовом поле";
    case INPUT_INVALID_DATE_FORMAT: return "неверный формат даты (ожидается ДД.ММ.ГГГГ)";
    case INPUT_INVALID_DATE_VALUE: return "недопустимая дата: день, месяц или год вне диапазона";
    case INPUT_INVALID_UNN: return "неверный формат УНН (нужно ровно 9 цифр)";

    case FILE_NOT_FOUND: return "файл не найден или защищён от чтения";
    case FILE_WRITE_ERROR: return "не удалось открыть файл для записи или записать данные";
    case FILE_INVALID_FORMAT: return "неверный формат файла или повреждённые данные";
    case FILE_VERIFY_FAILED: return "проверка чтения не пройдена: данные не совпадают";

    case CONTAINER_EMPTY: return "попытка удаления из пустого контейнера";
    case CONTAINER_INDEX_OUT_OF_RANGE: return "индекс выходит за пределы контейнера";
    case CONTAINER_EMPTY_ACCESS: return "обращение к началу или концу пустого контейнера";

    default: return "неизвестный код ошибки";
    }
}
}
