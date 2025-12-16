package videorentalsystem;

import java.util.*;
import java.text.DecimalFormat;

class FinancialReport {
    public String period;
    public double rentalIncome;
    public double fineIncome;
    public double damageCompensation;
    public double totalIncome;
    public int totalRentals;
    public int totalReturns;
    public double averageRentalCost;
}

class PopularMediaReport {
    public int inventoryNumber;
    public String title;
    public int rentalCount;
    public double totalRevenue;
    public double utilizationRate;
    public int totalDaysRented;
    public int totalDaysAvailable;
}

class ClientActivityReport {
    public int clientId;
    public String clientName;
    public int rentalCount;
    public double totalSpent;
    public double averageRentalCost;
    public String preferredGenres;
    public int overdueCount;
}

class InventoryReport {
    public MediaStatus status;
    public int count;
    public double totalValue;
    public List<String> details;
}

class OverdueReport {
    public int rentalId;
    public int clientId;
    public String clientName;
    public List<Integer> mediaNumbers;
    public int daysOverdue;
    public double currentFine;
    public String issueDate;
}

class ReportsManager {
    private UserManager userManager;
    private ClientManager clientManager;
    private MediaManager mediaManager;
    private RentalManager rentalManager;
    private String reportsFile;
    
    public ReportsManager(UserManager userManager, ClientManager clientManager, 
                         MediaManager mediaManager, RentalManager rentalManager,
                         String reportsFile) {
        this.userManager = userManager;
        this.clientManager = clientManager;
        this.mediaManager = mediaManager;
        this.rentalManager = rentalManager;
        this.reportsFile = reportsFile;
    }
    
    public FinancialReport generateFinancialReport(String startDate, String endDate) {
        FinancialReport report = new FinancialReport();
        report.period = startDate + " - " + endDate;
        report.rentalIncome = 0.0;
        report.fineIncome = 0.0;
        report.damageCompensation = 0.0;
        report.totalRentals = 0;
        report.totalReturns = 0;
        report.averageRentalCost = 0.0;
        
        List<Rental> rentals = rentalManager.getRentalsByDateRange(startDate, endDate);
        
        for (Rental rental : rentals) {
            if (rental.status == RentalStatus.COMPLETED) {
                report.totalReturns++;
                report.rentalIncome += rental.rentalCost;
                report.fineIncome += rental.overdueFine;
                report.damageCompensation += rental.damageCompensation;
            } else if (rental.status == RentalStatus.ACTIVE) {
                report.totalRentals++;
            }
        }
        
        report.totalIncome = report.rentalIncome + report.fineIncome + report.damageCompensation;
        if (report.totalReturns > 0) {
            report.averageRentalCost = report.rentalIncome / report.totalReturns;
        }
        
        return report;
    }
    
    public List<PopularMediaReport> generatePopularMediaReport(String startDate, String endDate, int limit) {
        List<PopularMediaReport> reports = new ArrayList<>();
        Map<Integer, PopularMediaReport> mediaStats = new HashMap<>();
        
        // Инициализируем статистику для всех носителей
        List<Media> allMedia = mediaManager.getAllMedia();
        for (Media media : allMedia) {
            PopularMediaReport report = new PopularMediaReport();
            report.inventoryNumber = media.inventoryNumber;
            report.title = media.title;
            report.rentalCount = 0;
            report.totalRevenue = 0.0;
            report.utilizationRate = 0.0;
            report.totalDaysRented = 0;
            report.totalDaysAvailable = 0;
            mediaStats.put(media.inventoryNumber, report);
        }
        
        // Собираем статистику из завершенных аренд
        List<Rental> rentals = rentalManager.getRentalsByDateRange(startDate, endDate);
        
        for (Rental rental : rentals) {
            if (rental.status == RentalStatus.COMPLETED) {
                for (RentedMedia media : rental.rentedMedia) {
                    PopularMediaReport report = mediaStats.get(media.inventoryNumber);
                    if (report != null) {
                        report.rentalCount++;
                        report.totalRevenue += rental.rentalCost;
                        // Упрощенный расчет дней аренды
                        int daysRented = Math.max(1, DateUtils.calculateDaysDifference(
                                rental.issueDate.substring(0, 10), 
                                rental.actualReturnDate.substring(0, 10)));
                        report.totalDaysRented += daysRented;
                    }
                }
            }
        }
        
        // Переносим данные в вектор и сортируем
        for (PopularMediaReport report : mediaStats.values()) {
            if (report.totalDaysAvailable > 0) {
                report.utilizationRate = (double)report.totalDaysRented / report.totalDaysAvailable * 100.0;
            }
            reports.add(report);
        }
        
        // Сортируем по количеству аренд (по убыванию)
        reports.sort((a, b) -> Integer.compare(b.rentalCount, a.rentalCount));
        
        // Ограничиваем количество результатов
        if (reports.size() > limit) {
            reports = reports.subList(0, limit);
        }
        
        return reports;
    }
    
    public List<ClientActivityReport> generateClientActivityReport(String startDate, String endDate, int limit) {
        List<ClientActivityReport> reports = new ArrayList<>();
        Map<Integer, ClientActivityReport> clientStats = new HashMap<>();
        
        // Инициализируем статистику для всех клиентов
        List<Client> allClients = clientManager.getAllClients();
        for (Client client : allClients) {
            ClientActivityReport report = new ClientActivityReport();
            report.clientId = client.clientId;
            report.clientName = client.getFullName();
            report.rentalCount = 0;
            report.totalSpent = 0.0;
            report.averageRentalCost = 0.0;
            report.preferredGenres = "";
            report.overdueCount = 0;
            clientStats.put(client.clientId, report);
        }
        
        // Собираем статистику из аренд
        List<Rental> rentals = rentalManager.getRentalsByDateRange(startDate, endDate);
        
        for (Rental rental : rentals) {
            if (rental.status == RentalStatus.COMPLETED) {
                ClientActivityReport report = clientStats.get(rental.clientId);
                if (report != null) {
                    report.rentalCount++;
                    report.totalSpent += rental.rentalCost + rental.overdueFine;
                    if (rental.isOverdue()) {
                        report.overdueCount++;
                    }
                }
            }
        }
        
        // Переносим данные в вектор и вычисляем средние значения
        for (ClientActivityReport report : clientStats.values()) {
            if (report.rentalCount > 0) {
                report.averageRentalCost = report.totalSpent / report.rentalCount;
            }
            reports.add(report);
        }
        
        // Сортируем по общим тратам (по убыванию)
        reports.sort((a, b) -> Double.compare(b.totalSpent, a.totalSpent));
        
        // Ограничиваем количество результатов
        if (reports.size() > limit) {
            reports = reports.subList(0, limit);
        }
        
        return reports;
    }
    
    public List<InventoryReport> generateInventoryReport() {
        List<InventoryReport> reports = new ArrayList<>();
        
        // Инициализируем отчеты для всех статусов
        Map<MediaStatus, InventoryReport> statusReports = new HashMap<>();
        
        List<Media> allMedia = mediaManager.getAllMedia();
        
        for (Media media : allMedia) {
            InventoryReport report = statusReports.computeIfAbsent(media.status, k -> new InventoryReport());
            report.status = media.status;
            report.count++;
            report.totalValue += media.fullValue;
            
            String detail = media.inventoryNumber + ": " + media.title + 
                          " (" + media.typeToString() + ")";
            if (report.details == null) {
                report.details = new ArrayList<>();
            }
            report.details.add(detail);
        }
        
        reports.addAll(statusReports.values());
        return reports;
    }
    
    public List<OverdueReport> generateOverdueReport() {
        List<OverdueReport> reports = new ArrayList<>();
        
        List<Rental> overdueRentals = rentalManager.getOverdueRentals();
        
        for (Rental rental : overdueRentals) {
            Client client = clientManager.findClientById(rental.clientId);
            if (client != null) {
                OverdueReport report = new OverdueReport();
                report.rentalId = rental.rentalId;
                report.clientId = rental.clientId;
                report.clientName = client.getFullName();
                report.daysOverdue = rental.getDaysOverdue();
                report.currentFine = rental.calculateOverdueFine();
                report.issueDate = rental.issueDate.substring(0, 10);
                
                report.mediaNumbers = new ArrayList<>();
                for (RentedMedia media : rental.rentedMedia) {
                    report.mediaNumbers.add(media.inventoryNumber);
                }
                
                reports.add(report);
            }
        }
        
        return reports;
    }
    
    public void printFinancialReport(FinancialReport report) {
        System.out.println("\n=== ФИНАНСОВЫЙ ОТЧЕТ ===");
        System.out.println("Период: " + report.period);
        
        DecimalFormat df = new DecimalFormat("#.##");
        System.out.println("Доходы от проката: " + df.format(report.rentalIncome) + " руб.");
        System.out.println("Доходы от штрафов: " + df.format(report.fineIncome) + " руб.");
        System.out.println("Компенсации за ущерб: " + df.format(report.damageCompensation) + " руб.");
        System.out.println("Общий доход: " + df.format(report.totalIncome) + " руб.");
        System.out.println("Количество аренд: " + report.totalRentals);
        System.out.println("Количество возвратов: " + report.totalReturns);
        System.out.println("Средняя стоимость аренды: " + df.format(report.averageRentalCost) + " руб.");
        System.out.println();
    }
    
    public void printPopularMediaReport(List<PopularMediaReport> reports) {
        System.out.println("\n=== ТОП АРЕНДУЕМЫХ НОСИТЕЛЕЙ ===");
        System.out.printf("%-10s %-30s %-10s %-15s %-15s%n", "Инв.№", "Название", "Аренды", "Доход (руб)", "Использование (%)");
        System.out.println("-".repeat(80));
        
        DecimalFormat df = new DecimalFormat("#.#");
        for (PopularMediaReport report : reports) {
            String title = report.title.length() > 25 ? report.title.substring(0, 25) + "..." : report.title;
            System.out.printf("%-10d %-30s %-10d %-15s %-15s%n",
                    report.inventoryNumber, title, report.rentalCount,
                    df.format(report.totalRevenue), df.format(report.utilizationRate));
        }
        System.out.println();
    }
    
    public void printClientActivityReport(List<ClientActivityReport> reports) {
        System.out.println("\n=== АКТИВНОСТЬ КЛИЕНТОВ ===");
        System.out.printf("%-30s %-8s %-15s %-15s %-10s%n", "Клиент", "Аренды", "Потрачено", "Средний чек", "Просрочки");
        System.out.println("-".repeat(78));
        
        DecimalFormat df = new DecimalFormat("#.##");
        for (ClientActivityReport report : reports) {
            String name = report.clientName.length() > 25 ? report.clientName.substring(0, 25) + "..." : report.clientName;
            System.out.printf("%-30s %-8d %-15s %-15s %-10d%n",
                    name, report.rentalCount, df.format(report.totalSpent),
                    df.format(report.averageRentalCost), report.overdueCount);
        }
        System.out.println();
    }
    
    public void printInventoryReport(List<InventoryReport> reports) {
        System.out.println("\n=== ОТЧЕТ ПО СКЛАДУ ===");
        
        DecimalFormat df = new DecimalFormat("#.##");
        for (InventoryReport report : reports) {
            System.out.print("\nСтатус: ");
            switch (report.status) {
                case AVAILABLE: System.out.print("Доступен"); break;
                case RENTED: System.out.print("Арендован"); break;
                case UNDER_RESTAURATION: System.out.print("На реставрации"); break;
                case DISPOSED: System.out.print("Списан"); break;
                default: System.out.print("Неизвестно"); break;
            }
            System.out.println(" (Количество: " + report.count + ", Стоимость: " + df.format(report.totalValue) + " руб.)");
            
            System.out.println("Детали:");
            if (report.details != null) {
                for (int i = 0; i < Math.min(report.details.size(), 10); i++) {
                    System.out.println("  " + report.details.get(i));
                }
                if (report.details.size() > 10) {
                    System.out.println("  ... и еще " + (report.details.size() - 10) + " позиций");
                }
            }
        }
        System.out.println();
    }
    
    public void printOverdueReport(List<OverdueReport> reports) {
        System.out.println("\n=== ПРОСРОЧЕННЫЕ АРЕНДЫ ===");
        if (reports.isEmpty()) {
            System.out.println("Просроченных аренд нет.");
        } else {
            System.out.printf("%-6s %-30s %-15s %-12s %-12s%n", "ID", "Клиент", "Инвентарные №", "Просрочка", "Штраф");
            System.out.println("-".repeat(85));
            
            DecimalFormat df = new DecimalFormat("#.##");
            for (OverdueReport report : reports) {
                String name = report.clientName.length() > 25 ? report.clientName.substring(0, 25) + "..." : report.clientName;
                
                StringBuilder mediaList = new StringBuilder();
                for (int i = 0; i < Math.min(report.mediaNumbers.size(), 3); i++) {
                    mediaList.append(report.mediaNumbers.get(i));
                    if (i < Math.min(report.mediaNumbers.size(), 3) - 1) mediaList.append(", ");
                }
                if (report.mediaNumbers.size() > 3) mediaList.append("...");
                
                System.out.printf("%-6d %-30s %-15s %-12d %-12s%n",
                        report.rentalId, name, mediaList.toString(),
                        report.daysOverdue, df.format(report.currentFine));
            }
        }
        System.out.println();
    }
    
    public void saveReport(String reportType, String content) {
        try {
            String timestamp = DateUtils.getCurrentDateTime();
            String reportEntry = timestamp + " [" + reportType + "] " + content;
            FileUtils.appendLine(reportsFile, reportEntry);
        } catch (Exception e) {
            System.err.println("Ошибка при сохранении отчета: " + e.getMessage());
        }
    }
    
    public List<String> getSavedReports() {
        try {
            return FileUtils.readLines(reportsFile);
        } catch (Exception e) {
            return new ArrayList<>();
        }
    }
}