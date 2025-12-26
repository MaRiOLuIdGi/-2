#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <algorithm>
#include <windows.h>

using namespace std;

//  меню
void showMenu();

// Функция для проверки длины строки
bool validateStringLength(const string& str, const string& fieldName, int maxLength = 40) {
    if (str.length() > maxLength) {
        cout << "Ошибка: " << fieldName << " не может превышать " << maxLength << " символов!" << endl;
        cout << "Введено: " << str.length() << " символов" << endl;
        return false;
    }
    return true;
}

// реализация стратегии 
//  расчет стоимости
class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double calculatePrice(double basePrice) const = 0;
    virtual string getStrategyName() const = 0;
    virtual string getDescription() const = 0;
};

//  стратегия - без скидки
class RegularPricingStrategy : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override {
        return basePrice; // Полная цена без скидок
    }

    string getStrategyName() const override {
        return "Обычная цена";
    }

    string getDescription() const override {
        return "Оплата полной стоимости товара";
    }
};

//  стратегия  со скидкой
class DiscountPricingStrategy : public PricingStrategy {
private:
    double discountPercent; // Процент скидки

public:
    DiscountPricingStrategy(double discount = 0.0) : discountPercent(discount) {
        if (discount < 0 || discount > 100) {
            throw invalid_argument("Скидка должна быть от 0 до 100%");
        }
    }

    double calculatePrice(double basePrice) const override {
        return basePrice * (1 - discountPercent / 100.0); // Цена со скидкой
    }

    string getStrategyName() const override {
        return "Со скидкой";
    }

    string getDescription() const override {
        return "Оплата со скидкой " + to_string((int)discountPercent) + "%";
    }

    double getDiscountPercent() const { return discountPercent; }
    void setDiscountPercent(double discount) {
        if (discount >= 0 && discount <= 100) {
            discountPercent = discount;
        }
    }
};

//  КЛАСС ТОВАР 
class Product {
private:
    string name;
    double basePrice;

public:
    Product() : name("Товар"), basePrice(1000.0) {}

    Product(const string& productName, double price) : name(productName), basePrice(price) {
        if (price < 0) {
            throw invalid_argument("Цена товара не может быть отрицательной");
        }
        if (!validateStringLength(productName, "Название товара")) {
            throw invalid_argument("Название товара превышает допустимую длину");
        }
    }

    string getName() const { return name; }
    double getBasePrice() const { return basePrice; }

    void displayInfo() const {
        cout << "Товар: " << name << ", базовая цена: " << fixed << setprecision(2)
            << basePrice << " руб." << endl;
    }
};

//  КЛАСС КЛИЕНТ
class Customer {
private:
    string lastName;
    string firstName;
    string phoneNumber;
    PricingStrategy* pricingStrategy; // Стратегия расчета цены

public:
    // Конструктор по умолчанию
    Customer() : lastName("Иванов"), firstName("Иван"), phoneNumber("+7-XXX-XXX-XX-XX") {
        pricingStrategy = new RegularPricingStrategy(); // По умолчанию без скидки
    }

    // Основной конструктор
    Customer(const string& last, const string& first, const string& phone,
        PricingStrategy* strategy)
        : lastName(last), firstName(first), phoneNumber(phone), pricingStrategy(strategy) {
        validateData(last, first, phone);
    }

    //  копирование
    Customer(const Customer& other)
        : lastName(other.lastName), firstName(other.firstName), phoneNumber(other.phoneNumber) {
        // Глубокое копирование стратегии
        if (dynamic_cast<RegularPricingStrategy*>(other.pricingStrategy)) {
            pricingStrategy = new RegularPricingStrategy();
        }
        else if (auto discount = dynamic_cast<DiscountPricingStrategy*>(other.pricingStrategy)) {
            pricingStrategy = new DiscountPricingStrategy(discount->getDiscountPercent());
        }
        else {
            pricingStrategy = new RegularPricingStrategy();
        }
    }

    // Оператор присваивания
    Customer& operator=(const Customer& other) {
        if (this != &other) {
            lastName = other.lastName;
            firstName = other.firstName;
            phoneNumber = other.phoneNumber;

            // Освобождаем старую стратегию
            delete pricingStrategy;

            // Глубокое копирование стратегии
            if (dynamic_cast<RegularPricingStrategy*>(other.pricingStrategy)) {
                pricingStrategy = new RegularPricingStrategy();
            }
            else if (auto discount = dynamic_cast<DiscountPricingStrategy*>(other.pricingStrategy)) {
                pricingStrategy = new DiscountPricingStrategy(discount->getDiscountPercent());
            }
            else {
                pricingStrategy = new RegularPricingStrategy();
            }
        }
        return *this;
    }

    // Деструктор
    ~Customer() {
        delete pricingStrategy;
    }

private:
    void validateData(const string& last, const string& first, const string& phone) {
        if (last.empty() || first.empty() || phone.empty()) {
            throw invalid_argument("ФИО и телефон не могут быть пустыми");
        }
        if (!validateStringLength(last, "Фамилия")) {
            throw invalid_argument("Фамилия превышает допустимую длину");
        }
        if (!validateStringLength(first, "Имя")) {
            throw invalid_argument("Имя превышает допустимую длину");
        }
        if (!validateStringLength(phone, "Телефон")) {
            throw invalid_argument("Телефон превышает допустимую длину");
        }
    }

public:
    // Рассчитать стоимость товара с использованием стратегии
    double calculateProductPrice(const Product& product) const {
        return pricingStrategy->calculatePrice(product.getBasePrice());
    }

    // Показать информацию о клиенте
    void displayInfo() const {
        cout << "========================================" << endl;
        cout << "          ИНФОРМАЦИЯ О КЛИЕНТЕ" << endl;
        cout << "========================================" << endl;
        cout << "ФИО:          " << lastName << " " << firstName << endl;
        cout << "Телефон:      " << phoneNumber << endl;
        cout << "Тип цены:     " << pricingStrategy->getStrategyName() << endl;
        cout << "Описание:     " << pricingStrategy->getDescription() << endl;
        cout << "========================================" << endl;
    }

    // Смена стратегии (например, при предоставлении скидки)
    void setPricingStrategy(PricingStrategy* newStrategy) {
        if (newStrategy) {
            delete pricingStrategy;
            pricingStrategy = newStrategy;
        }
    }

    // Геттеры
    string getLastName() const { return lastName; }
    string getFirstName() const { return firstName; }
    string getPhoneNumber() const { return phoneNumber; }
    string getFullName() const { return lastName + " " + firstName; }
    const PricingStrategy* getPricingStrategy() const { return pricingStrategy; }

    // Проверка типа стратегии
    bool hasDiscount() const {
        return dynamic_cast<DiscountPricingStrategy*>(pricingStrategy) != nullptr;
    }

    //  размер скидки 
    double getDiscountPercent() const {
        if (auto discount = dynamic_cast<DiscountPricingStrategy*>(pricingStrategy)) {
            return discount->getDiscountPercent();
        }
        return 0.0;
    }
};

// Singleton 
class ShopManager {
private:
    static const int MAX_CUSTOMERS = 100;
    static const int MAX_PRODUCTS = 10;

    Customer* customers[MAX_CUSTOMERS];
    Product products[MAX_PRODUCTS];
    int customerCount;
    int productCount;

    // Массив заказов (клиент -> список товаров)
    struct Order {
        Customer* customer;
        Product* product;
    };
    Order orders[MAX_CUSTOMERS * MAX_PRODUCTS];
    int orderCount;

    // Приватный конструктор для Singleton
    ShopManager() : customerCount(0), productCount(0), orderCount(0) {
        // Добавляем базовые товары
        products[productCount++] = Product("Смартфон", 25000.0);
        products[productCount++] = Product("Ноутбук", 50000.0);
        products[productCount++] = Product("Наушники", 8000.0);
        products[productCount++] = Product("Планшет", 12000.0);
    }
    // Запрещаем копирование
    ShopManager(const ShopManager&) = delete;
    ShopManager& operator=(const ShopManager&) = delete;

public:
    //  Singleton
    static ShopManager& getInstance() {
        static ShopManager instance;
        return instance;
    }
    // Деструктор
    ~ShopManager() {
        cout << "\nДеструктор ShopManager: освобождение памяти..." << endl;
        for (int i = 0; i < customerCount; i++) {
            delete customers[i];
        }
        cout << "Деструктор ShopManager: освобождена память для " << customerCount << " клиентов" << endl;
    }

    // Добавить клиента
    bool addCustomer(const Customer& customer) {
        if (customerCount >= MAX_CUSTOMERS) {
            cout << "Ошибка: достигнуто максимальное количество клиентов!" << endl;
            return false;
        }

        // Проверяем уникальность телефона
        for (int i = 0; i < customerCount; i++) {
            if (customers[i]->getPhoneNumber() == customer.getPhoneNumber()) {
                cout << "Ошибка: клиент с таким телефоном уже существует!" << endl;
                return false;
            }
        }

        customers[customerCount++] = new Customer(customer);
        return true;
    }

    // Добавить товар
    bool addProduct(const Product& product) {
        if (productCount >= MAX_PRODUCTS) {
            cout << "Ошибка: достигнуто максимальное количество товаров!" << endl;
            return false;
        }
        products[productCount++] = product;
        return true;
    }

    // Зарегистрировать заказ
    bool registerOrder(const string& customerLastName, const string& productName) {
        Customer* customer = findCustomerByLastName(customerLastName);
        if (!customer) {
            cout << "Ошибка: клиент не найден!" << endl;
            return false;
        }

        Product* product = nullptr;
        for (int i = 0; i < productCount; i++) {
            if (products[i].getName() == productName) {
                product = &products[i];
                break;
            }
        }

        if (!product) {
            cout << "Ошибка: товар не найден!" << endl;
            return false;
        }

        if (orderCount >= MAX_CUSTOMERS * MAX_PRODUCTS) {
            cout << "Ошибка: достигнуто максимальное количество заказов!" << endl;
            return false;
        }

        orders[orderCount].customer = customer;
        orders[orderCount].product = product;
        orderCount++;

        cout << "Заказ успешно зарегистрирован!" << endl;
        cout << "Клиент: " << customer->getFullName() << endl;
        cout << "Товар: " << product->getName() << endl;
        cout << "Цена со скидкой: " << fixed << setprecision(2)
            << customer->calculateProductPrice(*product) << " руб." << endl;
        return true;
    }

    // Найти клиента по фамилии (нечувствительно к регистру)
    Customer* findCustomerByLastName(const string& lastName) {
        if (customerCount == 0) {
            return nullptr;
        }

        string searchName = lastName;

        for (int i = 0; i < customerCount; i++) {
            string customerLastName = customers[i]->getLastName();

            // Простое сравнение без преобразования регистра
            if (customerLastName == searchName) {
                return customers[i];
            }
        }
        return nullptr;
    }

    // Показать список заказанных товаров для клиента
    void displayCustomerOrders(const string& lastName) {
        Customer* customer = findCustomerByLastName(lastName);
        if (!customer) {
            cout << "Клиент не найден!" << endl;
            return;
        }

        cout << "\n=== ЗАКАЗЫ КЛИЕНТА: " << customer->getFullName() << " ===" << endl;
        bool hasOrders = false;
        double totalAmount = 0.0;

        for (int i = 0; i < orderCount; i++) {
            if (orders[i].customer == customer) {
                hasOrders = true;
                double price = customer->calculateProductPrice(*orders[i].product);
                cout << "Товар: " << orders[i].product->getName()
                    << ", Цена: " << fixed << setprecision(2) << price << " руб." << endl;
                totalAmount += price;
            }
        }

        if (!hasOrders) {
            cout << "У клиента нет заказов!" << endl;
        }
        else {
            cout << "----------------------------------------" << endl;
            cout << "ОБЩАЯ СУММА ЗАКАЗА: " << fixed << setprecision(2)
                << totalAmount << " руб." << endl;
        }
    }

    // Показать всех клиентов
    void displayAllCustomers() const {
        if (customerCount == 0) {
            cout << "Список клиентов пуст!" << endl;
            return;
        }

        cout << "\n=== ВСЕ КЛИЕНТЫ ===" << endl;
        for (int i = 0; i < customerCount; i++) {
            customers[i]->displayInfo();
            cout << endl;
        }
    }

    // Показать всех клиентов (краткая версия для отладки)
    void displayAllCustomersShort() const {
        if (customerCount == 0) {
            cout << "Список клиентов пуст!" << endl;
            return;
        }

        cout << "\n=== СПИСОК ВСЕХ КЛИЕНТОВ ===" << endl;
        for (int i = 0; i < customerCount; i++) {
            cout << i + 1 << ". " << customers[i]->getLastName() << " "
                << customers[i]->getFirstName() << " - "
                << customers[i]->getPhoneNumber() << " ("
                << customers[i]->getPricingStrategy()->getStrategyName() << ")" << endl;
        }
    }

    // Показать все товары
    void displayAllProducts() const {
        if (productCount == 0) {
            cout << "Список товаров пуст!" << endl;
            return;
        }

        cout << "\n=== ВСЕ ТОВАРЫ ===" << endl;
        for (int i = 0; i < productCount; i++) {
            cout << (i + 1) << ". ";
            products[i].displayInfo();
        }
    }

    // МЕТОД ПОДСЧЕТА ОБЩЕЙ СТОИМОСТИ ВСЕХ ЗАКАЗОВ (основное требование задания)
    double calculateTotalOrdersAmount() const {
        if (orderCount == 0) {
            return 0.0;
        }

        double total = 0.0;
        for (int i = 0; i < orderCount; i++) {
            total += orders[i].customer->calculateProductPrice(*orders[i].product);
        }
        return total;
    }

    // Подсчет стоимости заказов по типу стратегии
    double calculateOrdersAmountByStrategyType(bool withDiscount) const {
        if (orderCount == 0) {
            return 0.0;
        }

        double total = 0.0;
        for (int i = 0; i < orderCount; i++) {
            if (orders[i].customer->hasDiscount() == withDiscount) {
                total += orders[i].customer->calculateProductPrice(*orders[i].product);
            }
        }
        return total;
    }

    // Показать статистику
    void displayStatistics() const {
        if (customerCount == 0) {
            cout << "Список клиентов пуст! Нет данных для статистики." << endl;
            return;
        }

        int regularCount = 0;
        int discountCount = 0;

        for (int i = 0; i < customerCount; i++) {
            if (customers[i]->hasDiscount()) {
                discountCount++;
            }
            else {
                regularCount++;
            }
        }

        double totalAmount = calculateTotalOrdersAmount();
        double regularAmount = calculateOrdersAmountByStrategyType(false);
        double discountAmount = calculateOrdersAmountByStrategyType(true);

        cout << "\n=== СТАТИСТИКА МАГАЗИНА ===" << endl;
        cout << "Общее количество клиентов: " << customerCount << endl;
        cout << "Клиентов без скидки: " << regularCount << endl;
        cout << "Клиентов со скидкой: " << discountCount << endl;
        cout << "Количество товаров: " << productCount << endl;
        cout << "Количество заказов: " << orderCount << endl;
        cout << "Общая стоимость всех заказов: " << fixed << setprecision(2) << totalAmount << " руб." << endl;
        cout << "Стоимость заказов по обычной цене: " << regularAmount << " руб." << endl;
        cout << "Стоимость заказов со скидкой: " << discountAmount << " руб." << endl;

        if (totalAmount > 0) {
            double discountPercentage = (discountAmount / totalAmount) * 100.0;
            cout << "Доля заказов со скидкой: " << setprecision(1) << discountPercentage << "%" << endl;
        }
    }

    // Геттеры
    int getCustomerCount() const { return customerCount; }
    int getProductCount() const { return productCount; }
    int getOrderCount() const { return orderCount; }
    const Product& getProduct(int index) const {
        if (index >= 0 && index < productCount) {
            return products[index];
        }
        throw out_of_range("Неверный индекс товара");
    }
};

// -------------------- ФУНКЦИИ ДЛЯ ВВОДА ДАННЫХ --------------------

bool containsOnlyLettersAndSpaces(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (isspace(c) || c == '-') continue;
        if (!isalpha(c) && static_cast<unsigned char>(c) < 128) {
            return false;
        }
    }
    return true;
}

string inputString(const string& prompt, bool checkLetters = false, int maxLength = 40) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty() || value.find_first_not_of(' ') == string::npos) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        if (!validateStringLength(value, "Поле ввода", maxLength)) {
            continue;
        }

        if (checkLetters && !containsOnlyLettersAndSpaces(value)) {
            cout << "Ошибка: можно использовать только буквы и пробелы!" << endl;
            continue;
        }

        return value;
    }
}

int inputInt(const string& prompt, int minVal = 0, int maxVal = 100) {
    int value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        try {
            size_t pos;
            value = stoi(input, &pos);
            if (pos != input.length()) {
                cout << "Ошибка: введите целое число без лишних символов!" << endl;
                continue;
            }
            if (value < minVal || value > maxVal) {
                cout << "Ошибка: число должно быть от " << minVal << " до " << maxVal << "!" << endl;
            }
            else {
                return value;
            }
        }
        catch (const exception&) {
            cout << "Ошибка: введите целое число!" << endl;
        }
    }
}

double inputDouble(const string& prompt, double minVal = 0, double maxVal = 100) {
    double value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        try {
            size_t pos;
            value = stod(input, &pos);
            if (pos != input.length()) {
                cout << "Ошибка: введите число без лишних символов!" << endl;
                continue;
            }
            if (value < minVal || value > maxVal) {
                cout << "Ошибка: число должно быть от " << fixed << setprecision(2) << minVal << " до " << maxVal << "!" << endl;
            }
            else {
                return value;
            }
        }
        catch (const exception&) {
            cout << "Ошибка: введите число!" << endl;
        }
    }
}

// Функция для выбора стратегии
PricingStrategy* selectPricingStrategy() {
    int choice;
    while (true) {
        cout << "Выберите тип клиента:" << endl;
        cout << "1 - Обычный клиент (полная цена)" << endl;
        cout << "2 - Клиент со скидкой" << endl;
        cout << "Ваш выбор: ";

        string input;
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        if (input.length() == 1 && (input[0] == '1' || input[0] == '2')) {
            choice = input[0] - '0';
            if (choice == 1) {
                return new RegularPricingStrategy();
            }
            else {
                double discount = inputDouble("Введите размер скидки (%): ", 0, 100);
                return new DiscountPricingStrategy(discount);
            }
        }
        else {
            cout << "Ошибка: выберите 1 или 2!" << endl;
        }
    }
}

// -------------------- ФУНКЦИИ МЕНЮ --------------------
void showMenu() {
    cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ МАГАЗИНОМ ===" << endl;
    cout << "1. Показать всех клиентов" << endl;
    cout << "2. Добавить клиента" << endl;
    cout << "3. Найти клиента по фамилии" << endl;
    cout << "4. Показать все товары" << endl;
    cout << "5. Добавить товар" << endl;
    cout << "6. Зарегистрировать заказ" << endl;
    cout << "7. Показать заказы клиента и сумму" << endl;
    cout << "8. Показать статистику" << endl;
    cout << "9. Изменить тип цены для клиента" << endl;
    cout << "0. Выход" << endl;
}

int inputMenuChoice() {
    int choice;
    while (true) {
        cout << "Выберите действие: ";
        string input;
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        if (input.length() == 1 && input[0] >= '0' && input[0] <= '9') {
            return input[0] - '0';
        }
        else {
            cout << "Ошибка: введите число от 0 до 9!" << endl;
        }
    }
}

// -------------------- ОСНОВНАЯ ФУНКЦИЯ --------------------
int main() {
    // Устанавливаем кодировки для правильного отображения русских символов
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    ShopManager& manager = ShopManager::getInstance();
    int choice;

    do {
        showMenu();
        choice = inputMenuChoice();

        try {
            switch (choice) {
            case 1: {
                manager.displayAllCustomers();
                break;
            }
            case 2: {
                cout << "\n=== ДОБАВЛЕНИЕ НОВОГО КЛИЕНТА ===" << endl;
                string lastName = inputString("Введите фамилию: ", true);
                string firstName = inputString("Введите имя: ", true);
                string phone = inputString("Введите телефон: ");

                PricingStrategy* strategy = selectPricingStrategy();
                Customer newCustomer(lastName, firstName, phone, strategy);

                if (manager.addCustomer(newCustomer)) {
                    cout << "Клиент успешно добавлен!" << endl;
                }
                break;
            }
            case 3: {
                cout << "\n=== ПОИСК КЛИЕНТА ПО ФАМИЛИИ ===" << endl;
                if (manager.getCustomerCount() == 0) {
                    cout << "Список клиентов пуст!" << endl;
                    break;
                }

                string lastName = inputString("Введите фамилию: ", true);
                Customer* found = manager.findCustomerByLastName(lastName);
                if (found) {
                    cout << "Клиент найден!" << endl;
                    found->displayInfo();
                }
                else {
                    cout << "Клиент с фамилией '" << lastName << "' не найден!" << endl;
                }
                break;
            }
            case 4: {
                manager.displayAllProducts();
                break;
            }
            case 5: {
                cout << "\n=== ДОБАВЛЕНИЕ НОВОГО ТОВАРА ===" << endl;
                string name = inputString("Введите название товара: ");
                double price = inputDouble("Введите цену товара: ", 0, 100000);

                Product newProduct(name, price);
                if (manager.addProduct(newProduct)) {
                    cout << "Товар успешно добавлен!" << endl;
                }
                break;
            }
            case 6: {
                cout << "\n=== РЕГИСТРАЦИЯ ЗАКАЗА ===" << endl;
                if (manager.getCustomerCount() == 0) {
                    cout << "Список клиентов пуст! Не для кого регистрировать заказ." << endl;
                    break;
                }
                if (manager.getProductCount() == 0) {
                    cout << "Список товаров пуст! Нечего заказывать." << endl;
                    break;
                }

                string lastName = inputString("Введите фамилию клиента: ", true);

                cout << "Доступные товары:" << endl;
                for (int i = 0; i < manager.getProductCount(); i++) {
                    cout << (i + 1) << ". " << manager.getProduct(i).getName()
                        << " - " << fixed << setprecision(2)
                        << manager.getProduct(i).getBasePrice() << " руб." << endl;
                }

                string productName = inputString("Введите название товара: ");
                manager.registerOrder(lastName, productName);
                break;
            }
            case 7: {
                cout << "\n=== ЗАКАЗЫ КЛИЕНТА ===" << endl;
                if (manager.getCustomerCount() == 0) {
                    cout << "Список клиентов пуст!" << endl;
                    break;
                }

                string lastName = inputString("Введите фамилию клиента: ", true);
                manager.displayCustomerOrders(lastName);
                break;
            }
            case 8: {
                cout << "\n=== ОБЩАЯ СТАТИСТИКА МАГАЗИНА ===" << endl;
                if (manager.getCustomerCount() == 0) {
                    cout << "Список клиентов пуст! Нет данных для статистики." << endl;
                    break;
                }

                double totalAmount = manager.calculateTotalOrdersAmount();
                cout << "Общая стоимость всех заказов: "
                    << fixed << setprecision(2) << totalAmount << " руб." << endl;
                manager.displayStatistics();
                break;
            }
            case 9: {
                cout << "\n=== ИЗМЕНЕНИЕ ТИПА ЦЕНЫ ДЛЯ КЛИЕНТА ===" << endl;
                if (manager.getCustomerCount() == 0) {
                    cout << "Список клиентов пуст! Не для кого изменять тип цены." << endl;
                    break;
                }

                string lastName = inputString("Введите фамилию клиента: ", true);
                Customer* customer = manager.findCustomerByLastName(lastName);

                if (customer) {
                    cout << "Текущий тип цены: " << customer->getPricingStrategy()->getDescription() << endl;
                    PricingStrategy* newStrategy = selectPricingStrategy();
                    customer->setPricingStrategy(newStrategy);
                    cout << "Тип цены успешно изменен!" << endl;
                    cout << "Новый тип цены: " << customer->getPricingStrategy()->getDescription() << endl;
                }
                else {
                    cout << "Клиент не найден!" << endl;
                }
                break;
            }

            case 0: {
                cout << "Выход из программы..." << endl;
                break;
            }
            default: {
                cout << "Неверный выбор меню!" << endl;
                break;
            }
            }
        }
        catch (const exception& e) {
            cerr << "Ошибка: " << e.what() << endl;
        }

    } while (choice != 0);

    cout << "РАБОТА ПРОГРАММЫ ЗАВЕРШЕНА" << endl;
    return 0;
}
