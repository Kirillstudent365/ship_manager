#include <iostream>
#include <vector>
#include <fstream>
#include <string>

// Перечисление для типов вывода
enum OutputFormat {
    SCREEN,
    TEXT_FILE,
    CSV_FILE
};

// Класс для настройки вывода
class OutputConfig {
public:
    // Устанавливаем формат вывода из строки
    void setFormat(const std::string& formatName) {
        if (formatName == "screen") {
            format = SCREEN;
        }
        else if (formatName == "txt") {
            format = TEXT_FILE;
        }
        else if (formatName == "csv") {
            format = CSV_FILE;
        }
        else {
            std::cout << "Неизвестный формат! Используется вывод на экран." << std::endl;
            format = SCREEN;
        }
    }

    // Получаем текущий формат
    OutputFormat getFormat() const {
        return format;
    }

    // Получаем имя формата в виде строки
    std::string getFormatName() const {
        if (format == SCREEN) return "экран";
        if (format == TEXT_FILE) return "текстовый файл";
        if (format == CSV_FILE) return "CSV файл";
        return "неизвестно";
    }

private:
    OutputFormat format = SCREEN;
};

// Класс для хранения информации о корабле
class Vessel {
public:
    // Конструктор по умолчанию
    Vessel() {}

    // Конструктор с параметрами
    Vessel(int projectNum, const std::string& vesselName, double vesselDisplacement) {
        projectNumber = projectNum;
        name = vesselName;
        displacement = vesselDisplacement;
    }

    // Вывод информации о корабле
    void display() const {
        std::cout << "Проект: " << projectNumber
                  << ", Название: " << name
                  << ", Водоизмещение: " << displacement << " т" << std::endl;
    }

    // Получение данных в текстовом формате
    std::string toText() const {
        return "Проект " + std::to_string(projectNumber) +
               ": " + name + " (" + std::to_string(displacement) + " т)";
    }

    // Получение данных в CSV формате
    std::string toCSV() const {
        return std::to_string(projectNumber) + "," +
               name + "," +
               std::to_string(displacement);
    }

    // Геттеры для полей
    int getProjectNumber() const { return projectNumber; }
    std::string getName() const { return name; }
    double getDisplacement() const { return displacement; }

private:
    int projectNumber = 0;
    std::string name = "Неизвестно";
    double displacement = 0.0;
};

// Класс для управления коллекцией кораблей
class FleetManager {
public:
    // Добавление корабля в коллекцию
    void addVessel(const Vessel& newVessel) {
        vessels.push_back(newVessel);
        std::cout << "Корабль добавлен: " << newVessel.getName() << std::endl;
    }

    // Вывод всех кораблей на экран
    void showAll() const {
        if (vessels.empty()) {
            std::cout << "В коллекции нет кораблей." << std::endl;
            return;
        }

        std::cout << "\n=== КОЛЛЕКЦИЯ КОРАБЛЕЙ ===" << std::endl;
        std::cout << "Всего кораблей: " << vessels.size() << std::endl;
        std::cout << "==========================" << std::endl;

        for (size_t i = 0; i < vessels.size(); i++) {
            std::cout << i + 1 << ". ";
            vessels[i].display();
        }
    }

    // Сохранение в текстовый файл
    void saveToTextFile(const std::string& filename) const {
        std::ofstream file(filename);

        if (!file.is_open()) {
            std::cout << "Ошибка: не удалось создать файл " << filename << std::endl;
            return;
        }

        file << "СПИСОК КОРАБЛЕЙ" << std::endl;
        file << "==============" << std::endl;

        for (size_t i = 0; i < vessels.size(); i++) {
            file << i + 1 << ". " << vessels[i].toText() << std::endl;
        }

        file.close();
        std::cout << "Данные сохранены в файл: " << filename << std::endl;
    }

    // Сохранение в CSV файл
    void saveToCSVFile(const std::string& filename) const {
        std::ofstream file(filename);

        if (!file.is_open()) {
            std::cout << "Ошибка: не удалось создать файл " << filename << std::endl;
            return;
        }

        // Заголовок таблицы
        file << "НомерПроекта,Название,Водоизмещение(т)" << std::endl;

        // Данные
        for (const auto& vessel : vessels) {
            file << vessel.toCSV() << std::endl;
        }

        file.close();
        std::cout << "Данные сохранены в CSV файл: " << filename << std::endl;
        std::cout << "Файл можно открыть в Excel или другом табличном редакторе." << std::endl;
    }

    // Получение количества кораблей
    size_t getCount() const {
        return vessels.size();
    }

private:
    std::vector<Vessel> vessels;
};

// Функция для получения данных о корабле от пользователя
Vessel getVesselFromUser(int shipNumber) {
    int projectNum;
    std::string name;
    double displacement;

    std::cout << "\n=== КОРАБЛЬ " << shipNumber << " ===" << std::endl;

    std::cout << "Введите номер проекта: ";
    std::cin >> projectNum;

    std::cout << "Введите название корабля: ";
    std::cin.ignore(); // Очищаем буфер после предыдущего ввода
    std::getline(std::cin, name);

    std::cout << "Введите водоизмещение (в тоннах): ";
    std::cin >> displacement;

    return Vessel(projectNum, name, displacement);
}

// Главная функция
int main() {
    // Устанавливаем русскую локаль для корректного отображения кириллицы
    setlocale(LC_ALL, "Russian");
    // Настройка формата вывода
    OutputConfig config;
    std::string formatChoice;

    std::cout << "\nВыберите формат вывода данных:" << std::endl;
    std::cout << "  screen - вывод на экран" << std::endl;
    std::cout << "  txt    - сохранение в текстовый файл" << std::endl;
    std::cout << "  csv    - сохранение в CSV файл (для Excel)" << std::endl;
    std::cout << "\nВаш выбор: ";
    std::cin >> formatChoice;

    config.setFormat(formatChoice);
    std::cout << "Выбран формат: " << config.getFormatName() << std::endl;

    // Ввод количества кораблей
    int vesselCount;
    std::cout << "\nСколько кораблей вы хотите добавить? ";
    std::cin >> vesselCount;

    if (vesselCount <= 0) {
        std::cout << "Количество должно быть положительным числом." << std::endl;
        return 1;
    }

    // Создание менеджера флота и добавление кораблей
    FleetManager fleet;

    for (int i = 0; i < vesselCount; i++) {
        Vessel newVessel = getVesselFromUser(i + 1);
        fleet.addVessel(newVessel);
    }

    // Обработка вывода в зависимости от выбранного формата


    switch (config.getFormat()) {
    case SCREEN:
        fleet.showAll();
        break;

    case TEXT_FILE:
        fleet.saveToTextFile("корабли.txt");
        // Также показываем на экране для проверки
        std::cout << "\nДля проверки выводим данные на экран:" << std::endl;
        fleet.showAll();
        break;

    case CSV_FILE:
        fleet.saveToCSVFile("корабли.csv");
        // Также показываем на экране для проверки
        std::cout << "\nДля проверки выводим данные на экране:" << std::endl;
        fleet.showAll();
        break;
    }
    std::cout << "Всего обработано кораблей: " << fleet.getCount() << std::endl;

    return 0;
}
