#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include "utils.h"
#include "user_management.h"
#include "media.h"
#include "clients.h"
#include "rentals.h"
#include "reports.h"

class VideoRentalSystem {
private:
    UserManager userManager;
    MediaManager mediaManager;
    ClientManager clientManager;
    RentalManager rentalManager;
    ReportsManager reportsManager;
    User currentUser;
    bool isLoggedIn;
    
public:
    VideoRentalSystem()
        : reportsManager(&userManager, &clientManager, &mediaManager, &rentalManager),
          isLoggedIn(false) {}
    
    void run() {
        std::cout << "==================================================" << std::endl;
        std::cout << "    СИСТЕМА УПРАВЛЕНИЯ ВИДЕОПРОКАТОМ v1.0" << std::endl;
        std::cout << "==================================================" << std::endl;
        
        while (true) {
            if (!isLoggedIn) {
                showLoginScreen();
            } else {
                showMainMenu();
            }
        }
    }
    
private:
    void showLoginScreen() {
        std::cout << "\n=== ВХОД В СИСТЕМУ ===" << std::endl;
        std::cout << "Введите имя пользователя: ";
        std::string username;
        std::cin >> username;
        
        std::cout << "Введите пароль: ";
        std::string password;
        std::cin >> password;
        
        if (userManager.login(username, password, currentUser)) {
            isLoggedIn = true;
            std::cout << "Добро пожаловать, " << currentUser.fullName << "!" << std::endl;
            std::cout << "Роль: " << currentUser.roleToString() << std::endl;
            std::cout << "Дата входа: " << currentUser.lastLoginDate << std::endl;
        } else {
            std::cout << "Неверное имя пользователя или пароль!" << std::endl;
            std::cout << "Попробуйте еще раз..." << std::endl;
        }
        
        pauseExecution();
    }
    
    void showMainMenu() {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << std::endl;
        std::cout << "Пользователь: " << currentUser.fullName << " (" << currentUser.roleToString() << ")" << std::endl;
        std::cout << "Текущая дата: " << DateUtils::getCurrentDate() << std::endl;
        std::cout << std::endl;
        
        std::cout << "1. Управление носителями" << std::endl;
        std::cout << "2. Управление клиентами" << std::endl;
        std::cout << "3. Оформление аренды" << std::endl;
        std::cout << "4. Оформление возврата" << std::endl;
        std::cout << "5. Отчеты" << std::endl;
        
        if (currentUser.role == UserRole::SENIOR_OPERATOR || currentUser.role == UserRole::ADMIN) {
            std::cout << "6. Отчеты за смену" << std::endl;
        }
        
        if (currentUser.role == UserRole::ADMIN) {
            std::cout << "7. Управление пользователями" << std::endl;
            std::cout << "8. Системные настройки" << std::endl;
        }
        
        std::cout << "0. Выход" << std::endl;
        
        int choice = getIntInput("Ваш выбор: ", 0, 8);
        
        switch (choice) {
            case 1: showMediaMenu(); break;
            case 2: showClientsMenu(); break;
            case 3: showRentalMenu(); break;
            case 4: showReturnMenu(); break;
            case 5: showReportsMenu(); break;
            case 6: if (currentUser.role >= UserRole::SENIOR_OPERATOR) showShiftReportsMenu(); break;
            case 7: if (currentUser.role == UserRole::ADMIN) showUserManagementMenu(); break;
            case 8: if (currentUser.role == UserRole::ADMIN) showSystemSettingsMenu(); break;
            case 0: 
                std::cout << "До свидания!" << std::endl;
                isLoggedIn = false;
                break;
        }
    }
    
    void showMediaMenu() {
        while (true) {
            std::cout << "\n=== УПРАВЛЕНИЕ НОСИТЕЛЯМИ ===" << std::endl;
            std::cout << "1. Просмотр всех носителей" << std::endl;
            std::cout << "2. Поиск носителей" << std::endl;
            std::cout << "3. Добавить носитель" << std::endl;
            std::cout << "4. Редактировать носитель" << std::endl;
            
            if (currentUser.role >= UserRole::SENIOR_OPERATOR) {
                std::cout << "5. Изменить статус носителя" << std::endl;
                std::cout << "6. Списать носитель" << std::endl;
            }
            
            std::cout << "0. Назад" << std::endl;
            
            int choice = getIntInput("Ваш выбор: ", 0, 6);
            
            switch (choice) {
                case 1: listAllMedia(); break;
                case 2: searchMedia(); break;
                case 3: addMedia(); break;
                case 4: editMedia(); break;
                case 5: if (currentUser.role >= UserRole::SENIOR_OPERATOR) changeMediaStatus(); break;
                case 6: if (currentUser.role >= UserRole::SENIOR_OPERATOR) disposeMedia(); break;
                case 0: return;
            }
        }
    }
    
    void showClientsMenu() {
        while (true) {
            std::cout << "\n=== УПРАВЛЕНИЕ КЛИЕНТАМИ ===" << std::endl;
            std::cout << "1. Просмотр всех клиентов" << std::endl;
            std::cout << "2. Поиск клиентов" << std::endl;
            std::cout << "3. Зарегистрировать нового клиента" << std::endl;
            std::cout << "4. Редактировать данные клиента" << std::endl;
            
            if (currentUser.role >= UserRole::SENIOR_OPERATOR) {
                std::cout << "5. Заблокировать клиента" << std::endl;
                std::cout << "6. Разблокировать клиента" << std::endl;
            }
            
            std::cout << "0. Назад" << std::endl;
            
            int choice = getIntInput("Ваш выбор: ", 0, 6);
            
            switch (choice) {
                case 1: listAllClients(); break;
                case 2: searchClients(); break;
                case 3: addClient(); break;
                case 4: editClient(); break;
                case 5: if (currentUser.role >= UserRole::SENIOR_OPERATOR) blockClient(); break;
                case 6: if (currentUser.role >= UserRole::SENIOR_OPERATOR) unblockClient(); break;
                case 0: return;
            }
        }
    }
    
    void showRentalMenu() {
        std::cout << "\n=== ОФОРМЛЕНИЕ АРЕНДЫ ===" << std::endl;
        
        // Шаг 1: Идентификация клиента
        std::cout << "Шаг 1: Поиск клиента" << std::endl;
        Client* client = findClient();
        if (!client) return;
        
        if (!client->canRent()) {
            std::cout << "Клиент заблокирован: " << client->blacklistReason << std::endl;
            pauseExecution();
            return;
        }
        
        // Шаг 2: Поиск носителей
        std::cout << "\nШаг 2: Поиск носителей" << std::endl;
        std::vector<Media> availableMedia = mediaManager.getAvailableMedia();
        if (availableMedia.empty()) {
            std::cout << "Нет доступных носителей!" << std::endl;
            pauseExecution();
            return;
        }
        
        std::cout << "Доступно носителей: " << availableMedia.size() << std::endl;
        
        // Показываем первые 10 носителей для выбора
        std::cout << "\nПервые 10 доступных носителей:" << std::endl;
        std::cout << std::left << std::setw(10) << "Инв.№" 
                  << std::setw(30) << "Название" 
                  << std::setw(15) << "Жанр" 
                  << std::setw(10) << "Рейтинг" 
                  << std::setw(10) << "Тариф" << std::endl;
        std::cout << std::string(75, '-') << std::endl;
        
        for (size_t i = 0; i < std::min(availableMedia.size(), size_t(10)); ++i) {
            const auto& media = availableMedia[i];
            std::cout << std::setw(10) << media.inventoryNumber
                      << std::setw(30) << (media.title.length() > 25 ? media.title.substr(0, 25) + "..." : media.title)
                      << std::setw(15) << media.genreToString()
                      << std::setw(10) << media.ageRatingToString()
                      << std::setw(10) << media.rentalRate << std::endl;
        }
        
        // Шаг 3: Выбор носителей
        std::vector<int> selectedMedia;
        std::cout << "\nШаг 3: Выбор носителей (введите инвентарные номера через пробел, 0 для завершения): ";
        
        while (true) {
            int mediaNum = getIntInput("", 0, 999999);
            if (mediaNum == 0) break;
            
            // Проверяем доступность
            bool found = false;
            for (const auto& media : availableMedia) {
                if (media.inventoryNumber == mediaNum) {
                    selectedMedia.push_back(mediaNum);
                    found = true;
                    std::cout << "Добавлен носитель: " << media.title << std::endl;
                    break;
                }
            }
            
            if (!found) {
                std::cout << "Носитель с номером " << mediaNum << " не найден или недоступен!" << std::endl;
            }
        }
        
        if (selectedMedia.empty()) {
            std::cout << "Носители не выбраны. Аренда отменена." << std::endl;
            pauseExecution();
            return;
        }
        
        // Шаг 4: Установка срока аренды
        int rentalDays = getIntInput("\nШаг 4: Количество дней аренды (1-30): ", 1, 30);
        
        // Шаг 5: Создание аренды
        int rentalId = rentalManager.createRental(client->clientId, currentUser.id, rentalDays);
        
        // Добавляем носители
        double totalDeposit = 0.0;
        double totalRentalCost = 0.0;
        
        for (int mediaNum : selectedMedia) {
            Media media = mediaManager.getMediaByInventoryNumber(mediaNum);
            if (media.inventoryNumber != 0) {
                if (rentalManager.addMediaToRental(rentalId, mediaNum, media.rentalRate, media.fullValue)) {
                    totalDeposit += media.fullValue;
                    totalRentalCost += media.rentalRate * rentalDays;
                    // Меняем статус носителя
                    mediaManager.changeMediaStatus(mediaNum, MediaStatus::RENTED);
                }
            }
        }
        
        // Финальная стоимость с учетом скидок (можно добавить логику скидок)
        double finalCost = totalRentalCost;
        
        // Отображение итогов
        std::cout << "\n=== РАСЧЕТ СТОИМОСТИ ===" << std::endl;
        std::cout << "Залог: " << totalDeposit << " руб." << std::endl;
        std::cout << "Стоимость проката: " << finalCost << " руб." << std::endl;
        std::cout << "Итого к оплате: " << (totalDeposit + finalCost) << " руб." << std::endl;
        
        std::string paymentType;
        std::cout << "\nСпособ оплаты (наличные/карта): ";
        std::cin >> paymentType;
        
        rentalManager.finalizeRentalCost(rentalId, finalCost);
        
        std::cout << "\nАренда оформлена! ID аренды: " << rentalId << std::endl;
        std::cout << "Дата возврата: " << rentalManager.findRentalById(rentalId)->plannedReturnDate << std::endl;
        
        pauseExecution();
    }
    
    void showReturnMenu() {
        std::cout << "\n=== ОФОРМЛЕНИЕ ВОЗВРАТА ===" << std::endl;
        
        // Поиск аренды по номеру носителя
        int mediaNum = getIntInput("Введите инвентарный номер носителя: ", 1, 999999);
        
        Rental* rental = rentalManager.findRentalByMedia(mediaNum);
        if (!rental) {
            std::cout << "Активная аренда для этого носителя не найдена!" << std::endl;
            pauseExecution();
            return;
        }
        
        Client* client = clientManager.findClientById(rental->clientId);
        if (!client) {
            std::cout << "Клиент не найден!" << std::endl;
            pauseExecution();
            return;
        }
        
        // Отображение информации об аренде
        std::cout << "\nИнформация об аренде:" << std::endl;
        std::cout << "ID аренды: " << rental->rentalId << std::endl;
        std::cout << "Клиент: " << client->getFullName() << std::endl;
        std::cout << "Дата выдачи: " << rental->issueDate.substr(0, 10) << std::endl;
        std::cout << "Планируемая дата возврата: " << rental->plannedReturnDate << std::endl;
        
        // Проверка просрочки
        bool isOverdue = rental->isOverdue();
        if (isOverdue) {
            int daysOverdue = rental->getDaysOverdue();
            double fine = rental->calculateOverdueFine();
            std::cout << "ВНИМАНИЕ! Просрочка: " << daysOverdue << " дней" << std::endl;
            std::cout << "Штраф за просрочку: " << fine << " руб." << std::endl;
        } else {
            std::cout << "Возврат в срок." << std::endl;
        }
        
        // Проверка состояния носителя
        std::cout << "\nПроверка состояния носителя:" << std::endl;
        std::cout << "1. Без повреждений" << std::endl;
        std::cout << "2. Незначительные повреждения" << std::endl;
        std::cout << "3. Критические повреждения" << std::endl;
        std::cout << "4. Утерян" << std::endl;
        
        int conditionChoice = getIntInput("Состояние носителя: ", 1, 4);
        ReturnCondition condition = static_cast<ReturnCondition>(conditionChoice - 1);
        
        double damageCompensation = 0.0;
        if (condition == ReturnCondition::MINOR_DAMAGE) {
            damageCompensation = getDoubleInput("Сумма удержания за повреждения: ", 0.0, rental->depositAmount);
        } else if (condition == ReturnCondition::MAJOR_DAMAGE || condition == ReturnCondition::LOST) {
            // Находим полную стоимость носителя
            for (const auto& media : rental->rentedMedia) {
                if (media.inventoryNumber == mediaNum) {
                    damageCompensation = media.fullValue;
                    break;
                }
            }
        }
        
        // Расчет итоговой суммы
        double fine = rental->calculateOverdueFine();
        double returnAmount = rental->getTotalReturnAmount();
        
        std::cout << "\n=== РАСЧЕТ ВОЗВРАТА ===" << std::endl;
        std::cout << "Залог: " << rental->depositAmount << " руб." << std::endl;
        std::cout << "Штраф за просрочку: " << fine << " руб." << std::endl;
        std::cout << "Удержание за повреждения: " << damageCompensation << " руб." << std::endl;
        std::cout << "К возврату: " << returnAmount << " руб." << std::endl;
        
        if (returnAmount > 0) {
            std::cout << "Способ возврата (наличные/карта): ";
            std::string returnType;
            std::cin >> returnType;
        }
        
        // Обработка возврата
        std::map<int, ReturnCondition> conditions;
        conditions[mediaNum] = condition;
        
        rentalManager.processReturn(rental->rentalId, currentUser.id, conditions, damageCompensation);
        
        // Изменение статуса носителя
        MediaStatus newStatus;
        switch (condition) {
            case ReturnCondition::GOOD:
                newStatus = MediaStatus::AVAILABLE;
                break;
            case ReturnCondition::MINOR_DAMAGE:
                newStatus = MediaStatus::UNDER_RESTAURATION;
                break;
            case ReturnCondition::MAJOR_DAMAGE:
            case ReturnCondition::LOST:
                newStatus = MediaStatus::DISPOSED;
                break;
        }
        mediaManager.changeMediaStatus(mediaNum, newStatus);
        
        std::cout << "\nВозврат оформлен успешно!" << std::endl;
        pauseExecution();
    }
    
    void showReportsMenu() {
        while (true) {
            std::cout << "\n=== ОТЧЕТЫ ===" << std::endl;
            std::cout << "1. Финансовый отчет" << std::endl;
            std::cout << "2. Топ арендуемых носителей" << std::endl;
            std::cout << "3. Активность клиентов" << std::endl;
            std::cout << "4. Отчет по складу" << std::endl;
            std::cout << "5. Просроченные аренды" << std::endl;
            std::cout << "0. Назад" << std::endl;
            
            int choice = getIntInput("Ваш выбор: ", 0, 5);
            
            switch (choice) {
                case 1: showFinancialReport(); break;
                case 2: showPopularMediaReport(); break;
                case 3: showClientActivityReport(); break;
                case 4: showInventoryReport(); break;
                case 5: showOverdueReport(); break;
                case 0: return;
            }
        }
    }
    
    void listAllMedia() {
        std::vector<Media> allMedia = mediaManager.getAllMedia();
        
        if (allMedia.empty()) {
            std::cout << "Носители не найдены!" << std::endl;
            pauseExecution();
            return;
        }
        
        std::cout << "\n=== ВСЕ НОСИТЕЛИ ===" << std::endl;
        std::cout << std::left << std::setw(8) << "Инв.№" 
                  << std::setw(25) << "Название" 
                  << std::setw(12) << "Тип"
                  << std::setw(12) << "Жанр" 
                  << std::setw(8) << "Год"
                  << std::setw(10) << "Статус"
                  << std::setw(8) << "Тариф" << std::endl;
        std::cout << std::string(85, '-') << std::endl;
        
        for (const auto& media : allMedia) {
            std::cout << std::setw(8) << media.inventoryNumber
                      << std::setw(25) << (media.title.length() > 20 ? media.title.substr(0, 20) + "..." : media.title)
                      << std::setw(12) << media.typeToString()
                      << std::setw(12) << media.genreToString()
                      << std::setw(8) << media.releaseYear
                      << std::setw(10) << media.statusToString()
                      << std::setw(8) << std::fixed << std::setprecision(0) << media.rentalRate << std::endl;
        }
        
        std::cout << "\nВсего носителей: " << allMedia.size() << std::endl;
        pauseExecution();
    }
    
    void searchMedia() {
        std::cout << "\n=== ПОИСК НОСИТЕЛЕЙ ===" << std::endl;
        
        std::string searchTitle;
        std::cout << "Название (оставьте пустым для пропуска): ";
        std::cin.ignore();
        std::getline(std::cin, searchTitle);
        
        std::vector<Media> results = mediaManager.searchMedia(searchTitle);
        
        if (results.empty()) {
            std::cout << "Носители не найдены!" << std::endl;
        } else {
            std::cout << "\nНайдено " << results.size() << " носителей:" << std::endl;
            // Здесь можно показать результаты аналогично listAllMedia()
            for (const auto& media : results) {
                std::cout << "Инв.№ " << media.inventoryNumber << ": " << media.title 
                         << " (" << media.typeToString() << ", " << media.genreToString() 
                         << ", " << media.statusToString() << ")" << std::endl;
            }
        }
        
        pauseExecution();
    }
    
    void addMedia() {
        std::cout << "\n=== ДОБАВЛЕНИЕ НОСИТЕЛЯ ===" << std::endl;
        
        std::string title;
        std::cout << "Название: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        
        std::cout << "Тип носителя (1=DVD, 2=Blu-ray, 3=PS4, 4=PS5, 5=Xbox): ";
        int typeChoice = getIntInput("", 1, 5);
        MediaType type = static_cast<MediaType>(typeChoice - 1);
        
        std::cout << "Жанр (1-13, см. документацию): ";
        int genreChoice = getIntInput("", 1, 13);
        MediaGenre genre = static_cast<MediaGenre>(genreChoice - 1);
        
        int year = getIntInput("Год выпуска: ", 1900, 2025);
        
        std::string director;
        std::cout << "Режиссер/Разработчик: ";
        std::getline(std::cin, director);
        
        std::cout << "Возрастной рейтинг (1=0+, 2=6+, 3=12+, 4=16+, 5=18+): ";
        int ratingChoice = getIntInput("", 1, 5);
        AgeRating rating = static_cast<AgeRating>(ratingChoice - 1);
        
        double rentalRate = getDoubleInput("Стоимость проката в сутки: ", 1.0, 10000.0);
        double fullValue = getDoubleInput("Полная стоимость носителя: ", 1.0, 100000.0);
        
        std::string description;
        std::cout << "Описание: ";
        std::getline(std::cin, description);
        
        if (mediaManager.addMedia(title, type, genre, year, director, rating, rentalRate, fullValue, description)) {
            std::cout << "Носитель успешно добавлен!" << std::endl;
        } else {
            std::cout << "Ошибка при добавлении носителя!" << std::endl;
        }
        
        pauseExecution();
    }
    
    void listAllClients() {
        std::vector<Client> allClients = clientManager.getAllClients();
        
        if (allClients.empty()) {
            std::cout << "Клиенты не найдены!" << std::endl;
            pauseExecution();
            return;
        }
        
        std::cout << "\n=== ВСЕ КЛИЕНТЫ ===" << std::endl;
        std::cout << std::left << std::setw(8) << "ID" 
                  << std::setw(25) << "ФИО" 
                  << std::setw(15) << "Телефон"
                  << std::setw(15) << "Паспорт"
                  << std::setw(12) << "Статус"
                  << std::setw(10) << "Залог" << std::endl;
        std::cout << std::string(85, '-') << std::endl;
        
        for (const auto& client : allClients) {
            std::string fullName = client.getFullName();
            if (fullName.length() > 20) fullName = fullName.substr(0, 20) + "...";
            
            std::cout << std::setw(8) << client.clientId
                      << std::setw(25) << fullName
                      << std::setw(15) << client.phone
                      << std::setw(15) << client.passport
                      << std::setw(12) << client.statusToString()
                      << std::setw(10) << std::fixed << std::setprecision(2) << client.depositBalance << std::endl;
        }
        
        std::cout << "\nВсего клиентов: " << allClients.size() << std::endl;
        pauseExecution();
    }
    
    Client* findClient() {
        std::cout << "Поиск клиента:" << std::endl;
        std::cout << "1. По телефону" << std::endl;
        std::cout << "2. По паспорту" << std::endl;
        std::cout << "3. По ID" << std::endl;
        
        int searchChoice = getIntInput("Способ поиска: ", 1, 3);
        
        switch (searchChoice) {
            case 1: {
                std::string phone;
                std::cout << "Телефон: ";
                std::cin >> phone;
                return clientManager.findClientByPhone(phone);
            }
            case 2: {
                std::string passport;
                std::cout << "Паспорт: ";
                std::cin >> passport;
                return clientManager.findClientByPassport(passport);
            }
            case 3: {
                int clientId = getIntInput("ID клиента: ", 1, 999999);
                return clientManager.findClientById(clientId);
            }
        }
        return nullptr;
    }
    
    // Другие методы будут реализованы аналогично...
    
    int getIntInput(const std::string& prompt, int min, int max) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                if (value >= min && value <= max) {
                    return value;
                }
                std::cout << "Введите значение от " << min << " до " << max << std::endl;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Некорректный ввод! Попробуйте снова." << std::endl;
            }
        }
    }
    
    double getDoubleInput(const std::string& prompt, double min, double max) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                if (value >= min && value <= max) {
                    return value;
                }
                std::cout << "Введите значение от " << min << " до " << max << std::endl;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Некорректный ввод! Попробуйте снова." << std::endl;
            }
        }
    }
    
    void pauseExecution() {
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.ignore();
        std::cin.get();
    }
    
    // Заглушки для методов, которые нужно реализовать
    void editMedia() { std::cout << "Редактирование носителя - в разработке" << std::endl; pauseExecution(); }
    void changeMediaStatus() { std::cout << "Смена статуса носителя - в разработке" << std::endl; pauseExecution(); }
    void disposeMedia() { std::cout << "Списание носителя - в разработке" << std::endl; pauseExecution(); }
    void searchClients() { std::cout << "Поиск клиентов - в разработке" << std::endl; pauseExecution(); }
    void addClient() { std::cout << "Добавление клиента - в разработке" << std::endl; pauseExecution(); }
    void editClient() { std::cout << "Редактирование клиента - в разработке" << std::endl; pauseExecution(); }
    void blockClient() { std::cout << "Блокировка клиента - в разработке" << std::endl; pauseExecution(); }
    void unblockClient() { std::cout << "Разблокировка клиента - в разработке" << std::endl; pauseExecution(); }
    void showShiftReportsMenu() { std::cout << "Отчеты за смену - в разработке" << std::endl; pauseExecution(); }
    void showUserManagementMenu() { std::cout << "Управление пользователями - в разработке" << std::endl; pauseExecution(); }
    void showSystemSettingsMenu() { std::cout << "Системные настройки - в разработке" << std::endl; pauseExecution(); }
    void showFinancialReport() { std::cout << "Финансовый отчет - в разработке" << std::endl; pauseExecution(); }
    void showPopularMediaReport() { std::cout << "Топ носителей - в разработке" << std::endl; pauseExecution(); }
    void showClientActivityReport() { std::cout << "Активность клиентов - в разработке" << std::endl; pauseExecution(); }
    void showInventoryReport() { std::cout << "Отчет по складу - в разработке" << std::endl; pauseExecution(); }
    void showOverdueReport() { std::cout << "Просроченные аренды - в разработке" << std::endl; pauseExecution(); }
};

int main() {
    try {
        VideoRentalSystem system;
        system.run();
    } catch (const std::exception& e) {
        std::cout << "Произошла ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}