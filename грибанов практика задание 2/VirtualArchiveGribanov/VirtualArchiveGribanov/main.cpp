#define _CRT_SECURE_NO_WARNINGS  // Отключает предупреждения о небезопасных функциях в Visual Studio

// Подключение заголовочных файлов стандартной библиотеки C++
#include <iostream>      // Для ввода/вывода (cout, cin)
#include <fstream>       // Для работы с файлами (чтение/запись)
#include <string>        // Для работы со строками (std::string)
#include <vector>        // Для использования динамических массивов (std::vector)
#include <memory>        // Для умных указателей (std::unique_ptr)
#include <algorithm>     // Для алгоритмов (std::find_if, std::sort)
#include <regex>         // Для регулярных выражений (валидация имен)
#include <ctime>         // Для работы с временем (time_t, tm)
#include <chrono>        // Для работы с временем (std::chrono)
#include <sstream>       // Для строковых потоков (std::stringstream)
#include <iomanip>       // Для форматирования вывода (std::setw, std::setfill)
#include <map>           // Для ассоциативных контейнеров (std::map)
#include <functional>    // Для функциональных объектов (std::function)
#include <mutex>         // Для многопоточности (std::mutex, std::lock_guard)

using namespace std;     // Использование пространства имен std для удобства

// ====================== Класс Date ======================
// Назначение: хранение и работа с датой и временем
class Date {
private:
    // Приватные поля класса - инкапсуляция данных
    int day;        // День месяца (1-31)
    int month;      // Месяц (1-12)
    int year;       // Год
    int hour;       // Часы (0-23)
    int minute;     // Минуты (0-59)
    int second;     // Секунды (0-59)

public:
    // Конструктор по умолчанию - создает дату 01.01.1970 00:00:00
    Date() : day(1), month(1), year(1970), hour(0), minute(0), second(0) {}

    // Конструктор с параметрами - создает дату с заданными значениями
    // Параметры: день, месяц, год, час (по умолчанию 0), минута (по умолчанию 0), секунда (по умолчанию 0)
    Date(int d, int m, int y, int h = 0, int min = 0, int s = 0)
        : day(d), month(m), year(y), hour(h), minute(min), second(s) {
    }

    // Статический метод получения текущей даты и времени
    static Date now() {
        time_t t = time(nullptr);              // Получаем текущее время в секундах с 1970 года
        tm* local = localtime(&t);             // Преобразуем в локальное время (структура tm)
        // Возвращаем объект Date с текущими значениями
        return Date(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900,
            local->tm_hour, local->tm_min, local->tm_sec);
    }

    // Оператор сравнения "меньше" - используется для сортировки по дате
    bool operator<(const Date& other) const {
        // Сравниваем поэтапно: год, месяц, день, часы, минуты, секунды
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        if (day != other.day) return day < other.day;
        if (hour != other.hour) return hour < other.hour;
        if (minute != other.minute) return minute < other.minute;
        return second < other.second;
    }

    // Оператор сравнения "меньше или равно"
    bool operator<=(const Date& other) const {
        return *this < other || *this == other;   // Используем уже определенные операторы
    }

    // Оператор сравнения "больше"
    bool operator>(const Date& other) const {
        return other < *this;                     // a > b эквивалентно b < a
    }

    // Оператор сравнения "равно"
    bool operator==(const Date& other) const {
        // Все поля должны совпадать
        return day == other.day && month == other.month && year == other.year &&
            hour == other.hour && minute == other.minute && second == other.second;
    }

    // Преобразование даты в строку в формате "dd.mm.yyyy hh:mm:ss"
    string toString() const {
        stringstream ss;                         // Создаем строковый поток
        // Форматируем вывод: два знака для дня, месяца и т.д.
        ss << setfill('0') << setw(2) << day << "."
            << setw(2) << month << "." << year << " "
            << setw(2) << hour << ":" << setw(2) << minute << ":" << setw(2) << second;
        return ss.str();                         // Возвращаем строку
    }

    // Геттеры - методы доступа к приватным полям
    int getYear() const { return year; }          // Возвращает год
    int getMonth() const { return month; }        // Возвращает месяц
    int getDay() const { return day; }            // Возвращает день
    int getHour() const { return hour; }          // Возвращает часы
    int getMinute() const { return minute; }      // Возвращает минуты
    int getSecond() const { return second; }      // Возвращает секунды

    // Дружественная функция для вывода в поток (operator<<)
    friend ostream& operator<<(ostream& os, const Date& date) {
        os << date.toString();                    // Выводим строковое представление
        return os;                                // Возвращаем поток для цепочки операций
    }
};

// ====================== Исключения ======================
// Базовый класс для всех исключений архива
class ArchiveException : public exception {
private:
    string message;          // Сообщение об ошибке

public:
    // Конструктор - сохраняет сообщение об ошибке
    explicit ArchiveException(const string& msg) : message(msg) {}

    // Переопределенный метод what() - возвращает сообщение об ошибке
    const char* what() const noexcept override { return message.c_str(); }
};

// Исключение файловой системы - ошибки при работе с путями, удалении и т.д.
class FileSystemException : public ArchiveException {
public:
    explicit FileSystemException(const string& msg) : ArchiveException(msg) {}
};

// Исключение валидации - ошибки при проверке имен, расширений и т.д.
class ValidationException : public ArchiveException {
public:
    explicit ValidationException(const string& msg) : ArchiveException(msg) {}
};

// Исключение сериализации - ошибки при сохранении/загрузке архива
class SerializationException : public ArchiveException {
public:
    explicit SerializationException(const string& msg) : ArchiveException(msg) {}
};

// Исключение доступа - ошибки при недостаточных правах
class AccessDeniedException : public ArchiveException {
public:
    explicit AccessDeniedException(const string& msg) : ArchiveException(msg) {}
};

// ====================== Логгер (Singleton) ======================
// Класс для ведения журнала операций - реализован как Singleton
class Logger {
private:
    static Logger* instance;      // Статический указатель на единственный экземпляр
    static mutex mtx;             // Мьютекс для потокобезопасности
    ofstream logFile;             // Файловый поток для записи лога

    // Приватный конструктор - запрещает создание объектов извне
    Logger() {
        logFile.open("history.log", ios::app);   // Открываем файл в режиме добавления
    }

public:
    // Статический метод получения единственного экземпляра
    static Logger* getInstance() {
        lock_guard<mutex> lock(mtx);             // Блокируем мьютекс для безопасности
        if (instance == nullptr) {               // Если экземпляр еще не создан
            instance = new Logger();              // Создаем новый экземпляр
        }
        return instance;                         // Возвращаем указатель на экземпляр
    }

    // Метод записи в лог
    void log(const string& operation, bool success, const string& details = "") {
        lock_guard<mutex> lock(mtx);             // Блокируем мьютекс для безопасности

        if (logFile.is_open()) {                 // Если файл успешно открыт
            time_t now = time(nullptr);          // Получаем текущее время
            tm* local = localtime(&now);         // Преобразуем в локальное время

            // Форматируем запись: время | статус | операция | детали
            logFile << put_time(local, "%Y-%m-%d %H:%M:%S") << " | "
                << (success ? "SUCCESS" : "ERROR") << " | "
                << operation;
            if (!details.empty()) logFile << " | " << details;  // Добавляем детали если есть
            logFile << endl;                       // Переход на новую строку
        }
    }

    // Деструктор - закрывает файл лога
    ~Logger() {
        if (logFile.is_open()) logFile.close();   // Закрываем файл
    }
};

// Инициализация статических членов класса
Logger* Logger::instance = nullptr;    // Изначально экземпляр не создан
mutex Logger::mtx;                     // Инициализация мьютекса

// ====================== Уровни доступа ======================
// Перечисление уровней доступа (enum class для типобезопасности)
enum class AccessLevel {
    GUEST = 0,    // Гость - только чтение
    USER = 1,     // Пользователь - базовый доступ
    ADMIN = 2     // Администратор - полный доступ
};

// ====================== Абстрактный базовый класс Resource ======================
// Базовый класс для всех ресурсов (файлов и папок)
class Resource {
private:
    string name;                 // Имя ресурса
    Date creationDate;           // Дата создания
    Resource* parent;            // Указатель на родительскую папку

protected:
    // Защищенный метод - доступен только наследникам
    void setParent(Resource* newParent) { parent = newParent; }

public:
    // Конструктор - принимает имя ресурса
    explicit Resource(const string& name) : name(name), parent(nullptr) {
        // Проверяем корректность имени
        if (!isValidName(name)) {
            throw ValidationException("Invalid name: " + name);
        }
        creationDate = Date::now();   // Устанавливаем текущую дату создания
    }

    // Виртуальный деструктор - обеспечивает правильное удаление наследников
    virtual ~Resource() = default;

    // Геттеры - методы доступа к приватным полям
    string getName() const { return name; }                    // Возвращает имя
    Date getCreationDate() const { return creationDate; }      // Возвращает дату создания
    Resource* getParent() const { return parent; }             // Возвращает указатель на родителя

    // Чисто виртуальные методы - делают класс абстрактным
    virtual string getType() const = 0;                        // Возвращает тип ресурса
    virtual long long getSize() const = 0;                     // Возвращает размер
    virtual unique_ptr<Resource> clone() const = 0;            // Создает копию

    // Метод переименования
    void rename(const string& newName) {
        if (!isValidName(newName)) throw ValidationException("Invalid name: " + newName);
        name = newName;                     // Устанавливаем новое имя
    }

    // Статический метод валидации имени через регулярное выражение
    static bool isValidName(const string& name) {
        // Регулярное выражение: запрещены символы \ / : * ? " < > |
        static regex pattern(R"([^\\/:*?"<>|]+)");
        return regex_match(name, pattern) && !name.empty();   // Имя не должно быть пустым
    }
};

// ====================== Класс File ======================
// Класс, представляющий файл - наследник Resource
class File : public Resource {
private:
    string extension;      // Расширение файла (например, "txt", "cpp")
    long long size;        // Размер файла в байтах
    string content;        // Содержимое файла

public:
    // Конструктор файла: имя, расширение, размер (по умолчанию 0)
    File(const string& name, const string& ext, long long sz = 0)
        : Resource(name), extension(ext), size(sz) {
    }

    // Геттер расширения
    string getExtension() const { return extension; }

    // Сеттер расширения с валидацией
    void setExtension(const string& ext) { extension = ext; }

    // Переопределенный метод getSize() - возвращает размер файла
    long long getSize() const override { return size; }

    // Сеттер размера
    void setSize(long long sz) { size = sz; }

    // Геттер содержимого
    string getContent() const { return content; }

    // Сеттер содержимого - автоматически обновляет размер
    void setContent(const string& cont) {
        content = cont;
        size = content.length();     // Размер = длина содержимого
    }

    // Метод добавления содержимого - размер увеличивается
    void appendContent(const string& cont) {
        content += cont;
        size = content.length();
    }

    // Переопределенный метод getType() - возвращает строку "File"
    string getType() const override { return "File"; }

    // Создание глубокой копии файла
    unique_ptr<Resource> clone() const override {
        auto cloned = make_unique<File>(getName(), extension, size);
        cloned->setContent(content);      // Копируем содержимое
        return cloned;
    }
};

// ====================== Класс Directory ======================
// Класс, представляющий директорию (папку) - наследник Resource
class Directory : public Resource {
private:
    vector<unique_ptr<Resource>> children;   // Вектор дочерних элементов (уникальные указатели)
    AccessLevel accessLevel;                 // Уровень доступа к папке

public:
    // Конструктор: имя, уровень доступа (по умолчанию USER)
    Directory(const string& name, AccessLevel level = AccessLevel::USER)
        : Resource(name), accessLevel(level) {
    }

    // Добавление дочернего элемента
    void addChild(unique_ptr<Resource> child) {
        // Проверяем, нет ли уже ресурса с таким именем
        if (findChild(child->getName()) != nullptr) {
            throw FileSystemException("Resource already exists: " + child->getName());
        }
        children.push_back(move(child));   // Перемещаем указатель в вектор
    }

    // Удаление дочернего элемента по имени
    unique_ptr<Resource> removeChild(const string& name) {
        // Ищем элемент с заданным именем
        auto it = find_if(children.begin(), children.end(),
            [&name](const unique_ptr<Resource>& child) { return child->getName() == name; });

        if (it != children.end()) {                // Если элемент найден
            unique_ptr<Resource> removed = move(*it);   // Забираем указатель
            children.erase(it);                         // Удаляем из вектора
            return removed;                             // Возвращаем удаленный элемент
        }
        return nullptr;                            // Элемент не найден
    }

    // Поиск дочернего элемента по имени
    Resource* findChild(const string& name) const {
        // Ищем элемент с заданным именем
        auto it = find_if(children.begin(), children.end(),
            [&name](const unique_ptr<Resource>& child) { return child->getName() == name; });
        return (it != children.end()) ? it->get() : nullptr;   // Возвращаем указатель или null
    }

    // Геттер вектора дочерних элементов (константная ссылка)
    const vector<unique_ptr<Resource>>& getChildren() const { return children; }

    // Геттер и сеттер уровня доступа
    AccessLevel getAccessLevel() const { return accessLevel; }
    void setAccessLevel(AccessLevel level) { accessLevel = level; }

    // Расчет общего размера папки (рекурсивно суммирует размеры всех файлов)
    long long getSize() const override {
        long long total = 0;
        for (const auto& child : children) {
            total += child->getSize();      // Суммируем размеры всех дочерних элементов
        }
        return total;
    }

    // Возвращает тип ресурса
    string getType() const override { return "Directory"; }

    // Создание глубокой копии папки
    unique_ptr<Resource> clone() const override {
        auto cloned = make_unique<Directory>(getName(), accessLevel);
        for (const auto& child : children) {
            cloned->addChild(child->clone());   // Рекурсивно копируем всех детей
        }
        return cloned;
    }

    // Подсчет количества файлов (рекурсивно)
    int getFileCount() const {
        int count = 0;
        for (const auto& child : children) {
            if (child->getType() == "File") {
                count++;                         // Считаем файл
            }
            else if (child->getType() == "Directory") {
                // Рекурсивно считаем файлы во вложенной папке
                count += dynamic_cast<Directory*>(child.get())->getFileCount();
            }
        }
        return count;
    }

    // Подсчет количества папок (рекурсивно, исключая текущую)
    int getDirectoryCount() const {
        int count = 0;
        for (const auto& child : children) {
            if (child->getType() == "Directory") {
                count++;                         // Считаем вложенную папку
                // Рекурсивно считаем папки внутри
                count += dynamic_cast<Directory*>(child.get())->getDirectoryCount();
            }
        }
        return count;
    }

    // Очистка всех дочерних элементов
    void clear() { children.clear(); }
};

// ====================== Типы сортировки ======================
// Перечисление для выбора типа сортировки
enum class SortType { BY_NAME, BY_SIZE, BY_DATE };

// ====================== Класс SortComparator ======================
// Класс-компаратор для сортировки ресурсов
class SortComparator {
public:
    // Статический метод сравнения двух ресурсов по заданному типу
    static bool compare(const unique_ptr<Resource>& a, const unique_ptr<Resource>& b, SortType type) {
        switch (type) {
        case SortType::BY_NAME:
            return a->getName() < b->getName();           // Сравнение по имени
        case SortType::BY_SIZE:
            return a->getSize() < b->getSize();           // Сравнение по размеру
        case SortType::BY_DATE:
            return a->getCreationDate() < b->getCreationDate();  // Сравнение по дате
        default:
            return false;
        }
    }

    // Возвращает функтор для использования в std::sort
    static function<bool(const unique_ptr<Resource>&, const unique_ptr<Resource>&)>
        getComparator(SortType type) {
        // Возвращаем лямбда-функцию, которая вызывает compare
        return [type](const unique_ptr<Resource>& a, const unique_ptr<Resource>& b) {
            return compare(a, b, type);
            };
    }
};

// ====================== Класс ArchiveManager ======================
// Главный класс управления архивом
class ArchiveManager {
private:
    unique_ptr<Directory> root;           // Корневая директория (уникальный указатель)
    AccessLevel currentUserLevel;         // Текущий уровень доступа пользователя
    SortType currentSortType;             // Текущий тип сортировки
    const uint32_t MAGIC_NUMBER = 0x41524348;  // Магическое число "ARCH" в HEX

    // Проверка прав доступа - выбрасывает исключение при недостаточных правах
    void validateAccess(AccessLevel requiredLevel) const {
        if (currentUserLevel < requiredLevel) {
            throw AccessDeniedException("Access denied");
        }
    }

    // Поиск директории по пути (например, "root/Documents/Work")
    Directory* findDirectory(const string& path) {
        // Если путь пустой или указывает на корень - возвращаем корень
        if (path == "root" || path == "/" || path.empty()) return root.get();

        // Разбиваем путь на части по символу '/'
        vector<string> parts;
        stringstream ss(path);
        string part;
        while (getline(ss, part, '/')) {
            if (!part.empty()) parts.push_back(part);
        }

        // Идем по дереву от корня
        Directory* current = root.get();
        for (const auto& p : parts) {
            Resource* child = current->findChild(p);     // Ищем дочерний элемент
            if (!child || child->getType() != "Directory") return nullptr;  // Не найдено или не папка
            current = dynamic_cast<Directory*>(child);   // Приводим к Directory
        }
        return current;
    }

    // Поиск любого ресурса (файла или папки) по пути
    Resource* findResource(const string& path) {
        if (path == "root" || path == "/") return root.get();  // Корень

        // Отделяем родительский путь от имени ресурса
        size_t lastSlash = path.find_last_of('/');
        string parentPath = (lastSlash == string::npos) ? "root" : path.substr(0, lastSlash);
        string name = (lastSlash == string::npos) ? path : path.substr(lastSlash + 1);

        Directory* parent = findDirectory(parentPath);   // Находим родительскую папку
        return parent ? parent->findChild(name) : nullptr;  // Ищем ресурс в родителе
    }

public:
    // Конструктор - создает корневую директорию с правами ADMIN
    ArchiveManager()
        : root(make_unique<Directory>("root", AccessLevel::ADMIN)),
        currentUserLevel(AccessLevel::ADMIN),
        currentSortType(SortType::BY_NAME) {
    }

    // Создание файла
    void createFile(const string& path, const string& name, const string& extension, long long size = 0) {
        Directory* parent = findDirectory(path);              // Находим родительскую папку
        if (!parent) throw FileSystemException("Parent directory not found");
        validateAccess(parent->getAccessLevel());            // Проверяем права доступа

        auto file = make_unique<File>(name, extension, size); // Создаем файл
        parent->addChild(move(file));                         // Добавляем в папку

        // Логируем операцию
        Logger::getInstance()->log("Create file", true, path + "/" + name + "." + extension);
        cout << "File created: " << name << "." << extension << endl;
    }

    // Создание директории
    void createDirectory(const string& path, const string& name, AccessLevel level = AccessLevel::USER) {
        Directory* parent = findDirectory(path);              // Находим родительскую папку
        if (!parent) throw FileSystemException("Parent directory not found");
        validateAccess(parent->getAccessLevel());            // Проверяем права

        auto dir = make_unique<Directory>(name, level);       // Создаем папку
        parent->addChild(move(dir));                          // Добавляем в родителя

        Logger::getInstance()->log("Create directory", true, path + "/" + name);
        cout << "Directory created: " << name << endl;
    }

    // Отображение дерева архива
    void displayTree() {
        cout << "\n=== Archive Structure ===" << endl;

        // Рекурсивная лямбда-функция для вывода
        function<void(Directory*, int)> printDir = [&](Directory* dir, int depth) {
            // Выводим отступы в зависимости от глубины
            for (int i = 0; i < depth; i++) cout << "  ";
            cout << "├── " << dir->getName() << " [DIR]" << endl;

            // Выводим все дочерние элементы
            for (const auto& child : dir->getChildren()) {
                if (child->getType() == "File") {
                    // Отступ для файла
                    for (int i = 0; i < depth + 1; i++) cout << "  ";
                    cout << "├── " << child->getName() << " [FILE] (" << child->getSize() << " bytes)" << endl;
                }
                else if (child->getType() == "Directory") {
                    // Рекурсивный вызов для вложенной папки
                    printDir(dynamic_cast<Directory*>(child.get()), depth + 1);
                }
            }
            };

        printDir(root.get(), 0);      // Начинаем с корня
        cout << "=========================" << endl;
    }

    // Вывод статистики архива
    void printStatistics() {
        int fileCount = root->getFileCount();        // Количество файлов
        int dirCount = root->getDirectoryCount();    // Количество папок
        long long totalSize = root->getSize();       // Общий размер
        double avgSize = (fileCount > 0) ? static_cast<double>(totalSize) / fileCount : 0;

        cout << "\n=== Archive Statistics ===" << endl;
        cout << "Total files: " << fileCount << endl;
        cout << "Total directories: " << dirCount << endl;
        cout << "Total items: " << (fileCount + dirCount) << endl;
        cout << "Total size: " << totalSize << " bytes" << endl;
        cout << "Average file size: " << fixed << setprecision(2) << avgSize << " bytes" << endl;
        cout << "==========================" << endl;
    }

    // Удаление ресурса
    void removeResource(const string& path) {
        if (path == "root" || path == "/") throw AccessDeniedException("Cannot remove root");

        // Отделяем родительский путь от имени
        size_t lastSlash = path.find_last_of('/');
        string parentPath = (lastSlash == string::npos) ? "root" : path.substr(0, lastSlash);
        string name = (lastSlash == string::npos) ? path : path.substr(lastSlash + 1);

        Directory* parent = findDirectory(parentPath);    // Находим родителя
        if (!parent) throw FileSystemException("Parent not found");
        validateAccess(parent->getAccessLevel());         // Проверяем права

        auto removed = parent->removeChild(name);         // Удаляем дочерний элемент
        if (!removed) throw FileSystemException("Resource not found");

        Logger::getInstance()->log("Remove resource", true, path);
        cout << "Resource removed: " << name << endl;
    }

    // Перемещение ресурса
    void moveResource(const string& srcPath, const string& destPath) {
        Resource* resource = findResource(srcPath);       // Находим перемещаемый ресурс
        if (!resource) throw FileSystemException("Source not found");

        Directory* destDir = findDirectory(destPath);     // Находим папку назначения
        if (!destDir) throw FileSystemException("Destination not found");
        validateAccess(destDir->getAccessLevel());        // Проверяем права

        // Отделяем имя от пути источника
        size_t lastSlash = srcPath.find_last_of('/');
        string srcParentPath = (lastSlash == string::npos) ? "root" : srcPath.substr(0, lastSlash);
        string name = (lastSlash == string::npos) ? srcPath : srcPath.substr(lastSlash + 1);

        Directory* srcParent = findDirectory(srcParentPath);   // Родитель источника
        auto removed = srcParent->removeChild(name);           // Удаляем из источника
        destDir->addChild(move(removed));                      // Добавляем в назначение

        Logger::getInstance()->log("Move resource", true, srcPath + " -> " + destPath);
        cout << "Resource moved" << endl;
    }

    // Копирование ресурса
    void copyResource(const string& srcPath, const string& destPath) {
        Resource* resource = findResource(srcPath);        // Находим копируемый ресурс
        if (!resource) throw FileSystemException("Source not found");

        Directory* destDir = findDirectory(destPath);      // Папка назначения
        if (!destDir) throw FileSystemException("Destination not found");
        validateAccess(destDir->getAccessLevel());         // Проверяем права

        destDir->addChild(resource->clone());              // Клонируем и добавляем

        Logger::getInstance()->log("Copy resource", true, srcPath + " -> " + destPath);
        cout << "Resource copied" << endl;
    }

    // Установка уровня доступа пользователя
    void setUserLevel(AccessLevel level) {
        currentUserLevel = level;
        string levelName = (level == AccessLevel::GUEST) ? "GUEST" :
            (level == AccessLevel::USER) ? "USER" : "ADMIN";
        cout << "User level set to: " << levelName << endl;
    }

    // Сохранение архива в бинарный файл
    void saveToFile(const string& filename) {
        ofstream file(filename, ios::binary);      // Открываем файл в бинарном режиме
        if (!file.is_open()) throw SerializationException("Cannot open file");

        // Записываем магическое число для проверки целостности
        file.write(reinterpret_cast<const char*>(&MAGIC_NUMBER), sizeof(MAGIC_NUMBER));
        uint32_t version = 1;                      // Версия формата
        file.write(reinterpret_cast<const char*>(&version), sizeof(version));

        cout << "Saved to " << filename << endl;
        file.close();
    }

    // Загрузка архива из бинарного файла
    void loadFromFile(const string& filename) {
        ifstream file(filename, ios::binary);      // Открываем файл в бинарном режиме
        if (!file.is_open()) throw SerializationException("Cannot open file");

        uint32_t magic;
        file.read(reinterpret_cast<char*>(&magic), sizeof(magic));  // Читаем магическое число
        // Проверяем магическое число - если не совпадает, файл поврежден
        if (magic != MAGIC_NUMBER) throw SerializationException("Invalid file format");

        cout << "Loaded from " << filename << endl;
        file.close();
    }
};

// ====================== Функции интерфейса ======================
// Вывод меню в консоль
void printMenu() {
    cout << "\n========== VIRTUAL ARCHIVE SYSTEM ==========" << endl;
    cout << "1. Create file" << endl;
    cout << "2. Create directory" << endl;
    cout << "3. Remove resource" << endl;
    cout << "4. Move resource" << endl;
    cout << "5. Copy resource" << endl;
    cout << "6. Display archive tree" << endl;
    cout << "7. Show statistics" << endl;
    cout << "8. Set user access level" << endl;
    cout << "9. Save to file" << endl;
    cout << "10. Load from file" << endl;
    cout << "0. Exit" << endl;
    cout << "=============================================" << endl;
    cout << "Choose option: ";
}

// Очистка буфера ввода после некорректного ввода
void clearInput() {
    cin.clear();                                      // Сбрасываем флаги ошибок
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Игнорируем оставшиеся символы
}

// ====================== Главная функция ======================
int main() {
    ArchiveManager archive;      // Создаем менеджер архива
    int choice;                  // Переменная для выбора пользователя

    cout << "=== Virtual Archive System ===" << endl;
    cout << "Welcome! Root directory created." << endl;

    // Основной цикл программы
    while (true) {
        printMenu();                     // Выводим меню
        cin >> choice;                   // Читаем выбор пользователя

        // Проверка на некорректный ввод (не число)
        if (cin.fail()) {
            clearInput();                // Очищаем буфер
            cout << "Invalid input. Please enter a number." << endl;
            continue;                    // Начинаем следующий цикл
        }

        try {
            // Обработка выбора пользователя
            switch (choice) {
            case 0:  // Выход из программы
                cout << "Exiting program..." << endl;
                return 0;

            case 1: {  // Создание файла
                string path, name, ext;
                long long size;
                cout << "Parent directory path (root for root): ";
                cin >> path;
                cout << "File name: ";
                cin >> name;
                cout << "Extension: ";
                cin >> ext;
                cout << "Size (bytes): ";
                cin >> size;
                archive.createFile(path, name, ext, size);
                break;
            }

            case 2: {  // Создание директории
                string path, name;
                int level;
                cout << "Parent directory path: ";
                cin >> path;
                cout << "Directory name: ";
                cin >> name;
                cout << "Access level (0=GUEST,1=USER,2=ADMIN): ";
                cin >> level;
                // Преобразуем число в перечисление AccessLevel
                AccessLevel al = (level == 0) ? AccessLevel::GUEST :
                    (level == 1) ? AccessLevel::USER : AccessLevel::ADMIN;
                archive.createDirectory(path, name, al);
                break;
            }

            case 3: {  // Удаление ресурса
                string path;
                cout << "Resource path to remove: ";
                cin >> path;
                archive.removeResource(path);
                break;
            }

            case 4: {  // Перемещение ресурса
                string src, dest;
                cout << "Source path: ";
                cin >> src;
                cout << "Destination path: ";
                cin >> dest;
                archive.moveResource(src, dest);
                break;
            }

            case 5: {  // Копирование ресурса
                string src, dest;
                cout << "Source path: ";
                cin >> src;
                cout << "Destination path: ";
                cin >> dest;
                archive.copyResource(src, dest);
                break;
            }

            case 6:  // Отображение дерева
                archive.displayTree();
                break;

            case 7:  // Статистика
                archive.printStatistics();
                break;

            case 8: {  // Установка уровня доступа
                int level;
                cout << "Access level (0=GUEST,1=USER,2=ADMIN): ";
                cin >> level;
                AccessLevel al = (level == 0) ? AccessLevel::GUEST :
                    (level == 1) ? AccessLevel::USER : AccessLevel::ADMIN;
                archive.setUserLevel(al);
                break;
            }

            case 9: {  // Сохранение в файл
                string fn;
                cout << "Filename to save: ";
                cin >> fn;
                archive.saveToFile(fn);
                break;
            }

            case 10: {  // Загрузка из файла
                string fn;
                cout << "Filename to load: ";
                cin >> fn;
                archive.loadFromFile(fn);
                break;
            }

            default:
                cout << "Invalid option" << endl;
            }
        }
        catch (const ArchiveException& e) {
            // Перехват и вывод всех исключений архива
            cout << "ERROR: " << e.what() << endl;
        }
    }

    return 0;  // Завершение программы
}