package videorentalsystem;

import java.util.*;

public class VideoRentalSystem {
    private UserManager userManager;
    private MediaManager mediaManager;
    private ClientManager clientManager;
    private RentalManager rentalManager;
    private ReportsManager reportsManager;
    private User currentUser;
    private boolean isLoggedIn;
    private Scanner scanner;
    
    public VideoRentalSystem() throws Exception {
        this.userManager = new UserManager("data/users.txt");
        this.mediaManager = new MediaManager("data/media.txt");
        this.clientManager = new ClientManager("data/clients.txt");
        this.rentalManager = new RentalManager("data/rentals.txt");
        this.reportsManager = new ReportsManager(userManager, clientManager, mediaManager, rentalManager, "data/reports.txt");
        this.scanner = new Scanner(System.in);
        this.isLoggedIn = false;
    }
    
    public void run() {
        System.out.println("==================================================");
        System.out.println("    СИСТЕМА УПРАВЛЕНИЯ ВИДЕОПРОКАТОМ v1.0");
        System.out.println("==================================================");
        
        while (true) {
            if (!isLoggedIn) {
                showLoginScreen();
            } else {
                showMainMenu();
            }
        }
    }
    
    private void showLoginScreen() {
        System.out.println("\n=== ВХОД В СИСТЕМУ ===");
        System.out.print("Введите имя пользователя: ");
        String username = scanner.nextLine().trim();
        
        System.out.print("Введите пароль: ");
        String password = scanner.nextLine().trim();
        
        User loggedInUser = new User();
        if (userManager.login(username, password, loggedInUser)) {
            currentUser = loggedInUser;
            isLoggedIn = true;
            System.out.println("Добро пожаловать, " + currentUser.fullName + "!");
            System.out.println("Роль: " + currentUser.roleToString());
            System.out.println("Дата входа: " + currentUser.lastLoginDate);
        } else {
            System.out.println("Неверное имя пользователя или пароль!");
            System.out.println("Попробуйте еще раз...");
        }
        
        pauseExecution();
    }
    
    private void showMainMenu() {
        System.out.println("\n=== ГЛАВНОЕ МЕНЮ ===");
        System.out.println("Пользователь: " + currentUser.fullName + " (" + currentUser.roleToString() + ")");
        System.out.println("Текущая дата: " + DateUtils.getCurrentDate());
        System.out.println();
        
        System.out.println("1. Управление носителями");
        System.out.println("2. Управление клиентами");
        System.out.println("3. Оформление аренды");
        System.out.println("4. Оформление возврата");
        System.out.println("5. Отчеты");
        
        if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) {
            System.out.println("6. Отчеты за смену");
        }
        
        if (currentUser.role == UserRole.ADMIN) {
            System.out.println("7. Управление пользователями");
            System.out.println("8. Системные настройки");
        }
        
        System.out.println("0. Выход");
        
        int choice = getIntInput("Ваш выбор: ", 0, 8);
        
        switch (choice) {
            case 1: showMediaMenu(); break;
            case 2: showClientsMenu(); break;
            case 3: showRentalMenu(); break;
            case 4: showReturnMenu(); break;
            case 5: showReportsMenu(); break;
            case 6: if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) showShiftReportsMenu(); break;
            case 7: if (currentUser.role == UserRole.ADMIN) showUserManagementMenu(); break;
            case 8: if (currentUser.role == UserRole.ADMIN) showSystemSettingsMenu(); break;
            case 0: 
                System.out.println("До свидания!");
                isLoggedIn = false;
                break;
        }
    }
    
    private void showMediaMenu() {
        while (true) {
            System.out.println("\n=== УПРАВЛЕНИЕ НОСИТЕЛЯМИ ===");
            System.out.println("1. Просмотр всех носителей");
            System.out.println("2. Поиск носителей");
            System.out.println("3. Добавить носитель");
            System.out.println("4. Редактировать носитель");
            
            if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) {
                System.out.println("5. Изменить статус носителя");
                System.out.println("6. Списать носитель");
            }
            
            System.out.println("0. Назад");
            
            int choice = getIntInput("Ваш выбор: ", 0, 6);
            
            switch (choice) {
                case 1: listAllMedia(); break;
                case 2: searchMedia(); break;
                case 3: addMedia(); break;
                case 4: editMedia(); break;
                case 5: if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) changeMediaStatus(); break;
                case 6: if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) disposeMedia(); break;
                case 0: return;
            }
        }
    }
    
    private void showClientsMenu() {
        while (true) {
            System.out.println("\n=== УПРАВЛЕНИЕ КЛИЕНТАМИ ===");
            System.out.println("1. Просмотр всех клиентов");
            System.out.println("2. Поиск клиентов");
            System.out.println("3. Зарегистрировать нового клиента");
            System.out.println("4. Редактировать данные клиента");
            
            if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) {
                System.out.println("5. Заблокировать клиента");
                System.out.println("6. Разблокировать клиента");
            }
            
            System.out.println("0. Назад");
            
            int choice = getIntInput("Ваш выбор: ", 0, 6);
            
            switch (choice) {
                case 1: listAllClients(); break;
                case 2: searchClients(); break;
                case 3: addClient(); break;
                case 4: editClient(); break;
                case 5: if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) blockClient(); break;
                case 6: if (currentUser.role.ordinal() >= UserRole.SENIOR_OPERATOR.ordinal()) unblockClient(); break;
                case 0: return;
            }
        }
    }
    
    private void showRentalMenu() {
        System.out.println("\n=== ОФОРМЛЕНИЕ АРЕНДЫ ===");
        
        // Шаг 1: Идентификация клиента
        System.out.println("Шаг 1: Поиск клиента");
        Client client = findClient();
        if (client == null) return;
        
        if (!client.canRent()) {
            System.out.println("Клиент заблокирован: " + client.blacklistReason);
            pauseExecution();
            return;
        }
        
        // Шаг 2: Поиск носителей
        System.out.println("\nШаг 2: Поиск носителей");
        List<Media> availableMedia = mediaManager.getAvailableMedia();
        if (availableMedia.isEmpty()) {
            System.out.println("Нет доступных носителей!");
            pauseExecution();
            return;
        }
        
        System.out.println("Доступно носителей: " + availableMedia.size());
        
        // Показываем первые 10 носителей для выбора
        System.out.println("\nПервые 10 доступных носителей:");
        System.out.printf("%-10s %-30s %-15s %-10s %-10s%n", "Инв.№", "Название", "Жанр", "Рейтинг", "Тариф");
        System.out.println("-".repeat(75));
        
        for (int i = 0; i < Math.min(availableMedia.size(), 10); i++) {
            Media media = availableMedia.get(i);
            String title = media.title.length() > 25 ? media.title.substring(0, 25) + "..." : media.title;
            System.out.printf("%-10d %-30s %-15s %-10s %-10.0f%n",
                    media.inventoryNumber, title, media.genreToString(),
                    media.ageRatingToString(), media.rentalRate);
        }
        
        // Шаг 3: Выбор носителей
        List<Integer> selectedMedia = new ArrayList<>();
        System.out.println("\nШаг 3: Выбор носителей (введите инвентарные номера через пробел, 0 для завершения): ");
        
        while (true) {
            int mediaNum = getIntInput("", 0, 999999);
            if (mediaNum == 0) break;
            
            // Проверяем доступность
            boolean found = false;
            for (Media media : availableMedia) {
                if (media.inventoryNumber == mediaNum) {
                    selectedMedia.add(mediaNum);
                    found = true;
                    System.out.println("Добавлен носитель: " + media.title);
                    break;
                }
            }
            
            if (!found) {
                System.out.println("Носитель с номером " + mediaNum + " не найден или недоступен!");
            }
        }
        
        if (selectedMedia.isEmpty()) {
            System.out.println("Носители не выбраны. Аренда отменена.");
            pauseExecution();
            return;
        }
        
        // Шаг 4: Установка срока аренды
        int rentalDays = getIntInput("\nШаг 4: Количество дней аренды (1-30): ", 1, 30);
        
        // Шаг 5: Создание аренды
        int rentalId = rentalManager.createRental(client.clientId, currentUser.id, rentalDays);
        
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
                    mediaManager.changeMediaStatus(mediaNum, MediaStatus.RENTED);
                }
            }
        }
        
        // Финальная стоимость с учетом скидок (можно добавить логику скидок)
        double finalCost = totalRentalCost;
        
        // Отображение итогов
        System.out.println("\n=== РАСЧЕТ СТОИМОСТИ ===");
        System.out.println("Залог: " + totalDeposit + " руб.");
        System.out.println("Стоимость проката: " + finalCost + " руб.");
        System.out.println("Итого к оплате: " + (totalDeposit + finalCost) + " руб.");
        
        System.out.print("\nСпособ оплаты (наличные/карта): ");
        String paymentType = scanner.nextLine().trim();
        
        rentalManager.finalizeRentalCost(rentalId, finalCost);
        
        System.out.println("\nАренда оформлена! ID аренды: " + rentalId);
        Rental rental = rentalManager.findRentalById(rentalId);
        if (rental != null) {
            System.out.println("Дата возврата: " + rental.plannedReturnDate);
        }
        
        pauseExecution();
    }
    
    private void showReturnMenu() {
        System.out.println("\n=== ОФОРМЛЕНИЕ ВОЗВРАТА ===");
        
        // Поиск аренды по номеру носителя
        int mediaNum = getIntInput("Введите инвентарный номер носителя: ", 1, 999999);
        
        Rental rental = rentalManager.findRentalByMedia(mediaNum);
        if (rental == null) {
            System.out.println("Активная аренда для этого носителя не найдена!");
            pauseExecution();
            return;
        }
        
        Client client = clientManager.findClientById(rental.clientId);
        if (client == null) {
            System.out.println("Клиент не найден!");
            pauseExecution();
            return;
        }
        
        // Отображение информации об аренде
        System.out.println("\nИнформация об аренде:");
        System.out.println("ID аренды: " + rental.rentalId);
        System.out.println("Клиент: " + client.getFullName());
        System.out.println("Дата выдачи: " + rental.issueDate.substring(0, 10));
        System.out.println("Планируемая дата возврата: " + rental.plannedReturnDate);
        
        // Проверка просрочки
        boolean isOverdue = rental.isOverdue();
        if (isOverdue) {
            int daysOverdue = rental.getDaysOverdue();
            double fine = rental.calculateOverdueFine();
            System.out.println("ВНИМАНИЕ! Просрочка: " + daysOverdue + " дней");
            System.out.println("Штраф за просрочку: " + fine + " руб.");
        } else {
            System.out.println("Возврат в срок.");
        }
        
        // Проверка состояния носителя
        System.out.println("\nПроверка состояния носителя:");
        System.out.println("1. Без повреждений");
        System.out.println("2. Незначительные повреждения");
        System.out.println("3. Критические повреждения");
        System.out.println("4. Утерян");
        
        int conditionChoice = getIntInput("Состояние носителя: ", 1, 4);
        ReturnCondition condition = ReturnCondition.values()[conditionChoice - 1];
        
        double damageCompensation = 0.0;
        if (condition == ReturnCondition.MINOR_DAMAGE) {
            damageCompensation = getDoubleInput("Сумма удержания за повреждения: ", 0.0, rental.depositAmount);
        } else if (condition == ReturnCondition.MAJOR_DAMAGE || condition == ReturnCondition.LOST) {
            // Находим полную стоимость носителя
            for (RentedMedia media : rental.rentedMedia) {
                if (media.inventoryNumber == mediaNum) {
                    damageCompensation = media.fullValue;
                    break;
                }
            }
        }
        
        // Расчет итоговой суммы
        double fine = rental.calculateOverdueFine();
        double returnAmount = rental.getTotalReturnAmount();
        
        System.out.println("\n=== РАСЧЕТ ВОЗВРАТА ===");
        System.out.println("Залог: " + rental.depositAmount + " руб.");
        System.out.println("Штраф за просрочку: " + fine + " руб.");
        System.out.println("Удержание за повреждения: " + damageCompensation + " руб.");
        System.out.println("К возврату: " + returnAmount + " руб.");
        
        if (returnAmount > 0) {
            System.out.print("Способ возврата (наличные/карта): ");
            String returnType = scanner.nextLine().trim();
        }
        
        // Обработка возврата
        Map<Integer, ReturnCondition> conditions = new HashMap<>();
        conditions.put(mediaNum, condition);
        
        rentalManager.processReturn(rental.rentalId, currentUser.id, conditions, damageCompensation);
        
        // Изменение статуса носителя
        MediaStatus newStatus;
        switch (condition) {
            case GOOD:
                newStatus = MediaStatus.AVAILABLE;
                break;
            case MINOR_DAMAGE:
                newStatus = MediaStatus.UNDER_RESTAURATION;
                break;
            case MAJOR_DAMAGE:
            case LOST:
                newStatus = MediaStatus.DISPOSED;
                break;
            default:
                newStatus = MediaStatus.AVAILABLE;
        }
        mediaManager.changeMediaStatus(mediaNum, newStatus);
        
        System.out.println("\nВозврат оформлен успешно!");
        pauseExecution();
    }
    
    private void showReportsMenu() {
        while (true) {
            System.out.println("\n=== ОТЧЕТЫ ===");
            System.out.println("1. Финансовый отчет");
            System.out.println("2. Топ арендуемых носителей");
            System.out.println("3. Активность клиентов");
            System.out.println("4. Отчет по складу");
            System.out.println("5. Просроченные аренды");
            System.out.println("0. Назад");
            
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
    
    private void listAllMedia() {
        List<Media> allMedia = mediaManager.getAllMedia();
        
        if (allMedia.isEmpty()) {
            System.out.println("Носители не найдены!");
            pauseExecution();
            return;
        }
        
        System.out.println("\n=== ВСЕ НОСИТЕЛИ ===");
        System.out.printf("%-8s %-25s %-12s %-12s %-8s %-10s %-8s%n", 
                "Инв.№", "Название", "Тип", "Жанр", "Год", "Статус", "Тариф");
        System.out.println("-".repeat(85));
        
        for (Media media : allMedia) {
            String title = media.title.length() > 20 ? media.title.substring(0, 20) + "..." : media.title;
            System.out.printf("%-8d %-25s %-12s %-12s %-8d %-10s %-8.0f%n",
                    media.inventoryNumber, title, media.typeToString(),
                    media.genreToString(), media.releaseYear, media.statusToString(),
                    media.rentalRate);
        }
        
        System.out.println("\nВсего носителей: " + allMedia.size());
        pauseExecution();
    }
    
    private void searchMedia() {
        System.out.println("\n=== ПОИСК НОСИТЕЛЕЙ ===");
        
        System.out.print("Название (оставьте пустым для пропуска): ");
        String searchTitle = scanner.nextLine().trim();
        
        List<Media> results = mediaManager.searchMedia(searchTitle, null, null, null, null, null, null);
        
        if (results.isEmpty()) {
            System.out.println("Носители не найдены!");
        } else {
            System.out.println("\nНайдено " + results.size() + " носителей:");
            for (Media media : results) {
                System.out.println("Инв.№ " + media.inventoryNumber + ": " + media.title + 
                                 " (" + media.typeToString() + ", " + media.genreToString() + 
                                 ", " + media.statusToString() + ")");
            }
        }
        
        pauseExecution();
    }
    
    private void addMedia() {
        System.out.println("\n=== ДОБАВЛЕНИЕ НОСИТЕЛЯ ===");
        
        System.out.print("Название: ");
        String title = scanner.nextLine().trim();
        
        System.out.print("Тип носителя (1=DVD, 2=Blu-ray, 3=PS4, 4=PS5, 5=Xbox): ");
        int typeChoice = getIntInput("", 1, 5);
        MediaType type = MediaType.values()[typeChoice - 1];
        
        System.out.print("Жанр (1-13, см. документацию): ");
        int genreChoice = getIntInput("", 1, 13);
        MediaGenre genre = MediaGenre.values()[genreChoice - 1];
        
        int year = getIntInput("Год выпуска: ", 1900, 2025);
        
        System.out.print("Режиссер/Разработчик: ");
        String director = scanner.nextLine().trim();
        
        System.out.print("Возрастной рейтинг (1=0+, 2=6+, 3=12+, 4=16+, 5=18+): ");
        int ratingChoice = getIntInput("", 1, 5);
        AgeRating rating = AgeRating.values()[ratingChoice - 1];
        
        double rentalRate = getDoubleInput("Стоимость проката в сутки: ", 1.0, 10000.0);
        double fullValue = getDoubleInput("Полная стоимость носителя: ", 1.0, 100000.0);
        
        System.out.print("Описание: ");
        String description = scanner.nextLine().trim();
        
        if (mediaManager.addMedia(title, type, genre, year, director, rating, rentalRate, fullValue, description)) {
            System.out.println("Носитель успешно добавлен!");
        } else {
            System.out.println("Ошибка при добавлении носителя!");
        }
        
        pauseExecution();
    }
    
    private void listAllClients() {
        List<Client> allClients = clientManager.getAllClients();
        
        if (allClients.isEmpty()) {
            System.out.println("Клиенты не найдены!");
            pauseExecution();
            return;
        }
        
        System.out.println("\n=== ВСЕ КЛИЕНТЫ ===");
        System.out.printf("%-8s %-25s %-15s %-15s %-12s %-10s%n", 
                "ID", "ФИО", "Телефон", "Паспорт", "Статус", "Залог");
        System.out.println("-".repeat(85));
        
        for (Client client : allClients) {
            String fullName = client.getFullName();
            if (fullName.length() > 20) fullName = fullName.substring(0, 20) + "...";
            
            System.out.printf("%-8d %-25s %-15s %-15s %-12s %-10.2f%n",
                    client.clientId, fullName, client.phone,
                    client.passport, client.statusToString(), client.depositBalance);
        }
        
        System.out.println("\nВсего клиентов: " + allClients.size());
        pauseExecution();
    }
    
    private Client findClient() {
        System.out.println("Поиск клиента:");
        System.out.println("1. По телефону");
        System.out.println("2. По паспорту");
        System.out.println("3. По ID");
        
        int searchChoice = getIntInput("Способ поиска: ", 1, 3);
        
        switch (searchChoice) {
            case 1: {
                System.out.print("Телефон: ");
                String phone = scanner.nextLine().trim();
                return clientManager.findClientByPhone(phone);
            }
            case 2: {
                System.out.print("Паспорт: ");
                String passport = scanner.nextLine().trim();
                return clientManager.findClientByPassport(passport);
            }
            case 3: {
                int clientId = getIntInput("ID клиента: ", 1, 999999);
                return clientManager.findClientById(clientId);
            }
        }
        return null;
    }
    
    // Вспомогательные методы
    private int getIntInput(String prompt, int min, int max) {
        while (true) {
            System.out.print(prompt);
            try {
                int value = Integer.parseInt(scanner.nextLine().trim());
                if (value >= min && value <= max) {
                    return value;
                }
                System.out.println("Введите значение от " + min + " до " + max);
            } catch (NumberFormatException e) {
                System.out.println("Некорректный ввод! Попробуйте снова.");
            }
        }
    }
    
    private double getDoubleInput(String prompt, double min, double max) {
        while (true) {
            System.out.print(prompt);
            try {
                double value = Double.parseDouble(scanner.nextLine().trim());
                if (value >= min && value <= max) {
                    return value;
                }
                System.out.println("Введите значение от " + min + " до " + max);
            } catch (NumberFormatException e) {
                System.out.println("Некорректный ввод! Попробуйте снова.");
            }
        }
    }
    
    private void pauseExecution() {
        System.out.print("\nНажмите Enter для продолжения...");
        scanner.nextLine();
    }
    
    // Заглушки для методов
    private void editMedia() { System.out.println("Редактирование носителя - в разработке"); pauseExecution(); }
    private void changeMediaStatus() { System.out.println("Смена статуса носителя - в разработке"); pauseExecution(); }
    private void disposeMedia() { System.out.println("Списание носителя - в разработке"); pauseExecution(); }
    private void searchClients() { System.out.println("Поиск клиентов - в разработке"); pauseExecution(); }
    private void addClient() { System.out.println("Добавление клиента - в разработке"); pauseExecution(); }
    private void editClient() { System.out.println("Редактирование клиента - в разработке"); pauseExecution(); }
    private void blockClient() { System.out.println("Блокировка клиента - в разработке"); pauseExecution(); }
    private void unblockClient() { System.out.println("Разблокировка клиента - в разработке"); pauseExecution(); }
    private void showShiftReportsMenu() { System.out.println("Отчеты за смену - в разработке"); pauseExecution(); }
    private void showUserManagementMenu() { System.out.println("Управление пользователями - в разработке"); pauseExecution(); }
    private void showSystemSettingsMenu() { System.out.println("Системные настройки - в разработке"); pauseExecution(); }
    private void showFinancialReport() { System.out.println("Финансовый отчет - в разработке"); pauseExecution(); }
    private void showPopularMediaReport() { System.out.println("Топ носителей - в разработке"); pauseExecution(); }
    private void showClientActivityReport() { System.out.println("Активность клиентов - в разработке"); pauseExecution(); }
    private void showInventoryReport() { System.out.println("Отчет по складу - в разработке"); pauseExecution(); }
    private void showOverdueReport() { System.out.println("Просроченные аренды - в разработке"); pauseExecution(); }
    
    public static void main(String[] args) {
        try {
            VideoRentalSystem system = new VideoRentalSystem();
            system.run();
        } catch (Exception e) {
            System.out.println("Произошла ошибка: " + e.getMessage());
            e.printStackTrace();
        }
    }
}