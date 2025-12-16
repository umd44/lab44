#ifndef REPORTS_H
#define REPORTS_H

#include "utils.h"
#include "user_management.h"
#include "clients.h"
#include "media.h"
#include "rentals.h"
#include <map>
#include <mutex>
#include <iostream>
#include <iomanip>

struct FinancialReport {
    std::string period;
    double rentalIncome;
    double fineIncome;
    double damageCompensation;
    double totalIncome;
    int totalRentals;
    int totalReturns;
    double averageRentalCost;
};

struct PopularMediaReport {
    int inventoryNumber;
    std::string title;
    int rentalCount;
    double totalRevenue;
    double utilizationRate;
    int totalDaysRented;
    int totalDaysAvailable;
};

struct ClientActivityReport {
    int clientId;
    std::string clientName;
    int rentalCount;
    double totalSpent;
    double averageRentalCost;
    std::string preferredGenres;
    int overdueCount;
};

struct InventoryReport {
    MediaStatus status;
    int count;
    double totalValue;
    std::vector<std::string> details;
};

struct OverdueReport {
    int rentalId;
    int clientId;
    std::string clientName;
    std::vector<int> mediaNumbers;
    int daysOverdue;
    double currentFine;
    std::string issueDate;
};

class ReportsManager {
private:
    UserManager* userManager;
    ClientManager* clientManager;
    MediaManager* mediaManager;
    RentalManager* rentalManager;
    std::string reportsFile;
    std::mutex reportsMutex;
    
public:
    ReportsManager(UserManager* um, ClientManager* cm, MediaManager* mm, RentalManager* rm,
                   const std::string& reportsFile = "data/reports.txt")
        : userManager(um), clientManager(cm), mediaManager(mm), 
          rentalManager(rm), reportsFile(reportsFile) {
        FileUtils::ensureFileExists(reportsFile);
    }
    
    FinancialReport generateFinancialReport(const std::string& startDate, const std::string& endDate) {
        FinancialReport report;
        report.period = startDate + " - " + endDate;
        report.rentalIncome = 0.0;
        report.fineIncome = 0.0;
        report.damageCompensation = 0.0;
        report.totalRentals = 0;
        report.totalReturns = 0;
        report.averageRentalCost = 0.0;
        
        std::vector<Rental> rentals = rentalManager->getRentalsByDateRange(startDate, endDate);
        
        for (const auto& rental : rentals) {
            if (rental.status == RentalStatus::COMPLETED) {
                report.totalReturns++;
                report.rentalIncome += rental.rentalCost;
                report.fineIncome += rental.overdueFine;
                report.damageCompensation += rental.damageCompensation;
            } else if (rental.status == RentalStatus::ACTIVE) {
                report.totalRentals++;
            }
        }
        
        report.totalIncome = report.rentalIncome + report.fineIncome + report.damageCompensation;
        if (report.totalReturns > 0) {
            report.averageRentalCost = report.rentalIncome / report.totalReturns;
        }
        
        return report;
    }
    
    std::vector<PopularMediaReport> generatePopularMediaReport(const std::string& startDate, const std::string& endDate, int limit = 10) {
        std::vector<PopularMediaReport> reports;
        std::map<int, PopularMediaReport> mediaStats;
        
        // Инициализируем статистику для всех носителей
        std::vector<Media> allMedia = mediaManager->getAllMedia();
        for (const auto& media : allMedia) {
            PopularMediaReport report;
            report.inventoryNumber = media.inventoryNumber;
            report.title = media.title;
            report.rentalCount = 0;
            report.totalRevenue = 0.0;
            report.utilizationRate = 0.0;
            report.totalDaysRented = 0;
            report.totalDaysAvailable = 0;
            mediaStats[media.inventoryNumber] = report;
        }
        
        // Собираем статистику из завершенных аренд
        std::vector<Rental> rentals = rentalManager->getRentalsByDateRange(startDate, endDate);
        
        for (const auto& rental : rentals) {
            if (rental.status == RentalStatus::COMPLETED) {
                for (const auto& media : rental.rentedMedia) {
                    auto it = mediaStats.find(media.inventoryNumber);
                    if (it != mediaStats.end()) {
                        it->second.rentalCount++;
                        it->second.totalRevenue += rental.rentalCost;
                        // Упрощенный расчет дней аренды
                        int daysRented = DateUtils::calculateDaysDifference(rental.issueDate.substr(0, 10), 
                                                                         rental.actualReturnDate.substr(0, 10));
                        it->second.totalDaysRented += std::max(1, daysRented);
                    }
                }
            }
        }
        
        // Переносим данные в вектор и сортируем
        for (auto& pair : mediaStats) {
            PopularMediaReport& report = pair.second;
            if (report.totalDaysAvailable > 0) {
                report.utilizationRate = (double)report.totalDaysRented / report.totalDaysAvailable * 100.0;
            }
            reports.push_back(report);
        }
        
        // Сортируем по количеству аренд (по убыванию)
        std::sort(reports.begin(), reports.end(), [](const PopularMediaReport& a, const PopularMediaReport& b) {
            return a.rentalCount > b.rentalCount;
        });
        
        // Ограничиваем количество результатов
        if (reports.size() > limit) {
            reports.resize(limit);
        }
        
        return reports;
    }
    
    std::vector<ClientActivityReport> generateClientActivityReport(const std::string& startDate, const std::string& endDate, int limit = 20) {
        std::vector<ClientActivityReport> reports;
        std::map<int, ClientActivityReport> clientStats;
        
        // Инициализируем статистику для всех клиентов
        std::vector<Client> allClients = clientManager->getAllClients();
        for (const auto& client : allClients) {
            ClientActivityReport report;
            report.clientId = client.clientId;
            report.clientName = client.getFullName();
            report.rentalCount = 0;
            report.totalSpent = 0.0;
            report.averageRentalCost = 0.0;
            report.preferredGenres = "";
            report.overdueCount = 0;
            clientStats[client.clientId] = report;
        }
        
        // Собираем статистику из аренд
        std::vector<Rental> rentals = rentalManager->getRentalsByDateRange(startDate, endDate);
        
        for (const auto& rental : rentals) {
            if (rental.status == RentalStatus::COMPLETED) {
                auto it = clientStats.find(rental.clientId);
                if (it != clientStats.end()) {
                    it->second.rentalCount++;
                    it->second.totalSpent += rental.rentalCost + rental.overdueFine;
                    if (rental.isOverdue()) {
                        it->second.overdueCount++;
                    }
                }
            }
        }
        
        // Переносим данные в вектор и вычисляем средние значения
        for (auto& pair : clientStats) {
            ClientActivityReport& report = pair.second;
            if (report.rentalCount > 0) {
                report.averageRentalCost = report.totalSpent / report.rentalCount;
            }
            reports.push_back(report);
        }
        
        // Сортируем по общим тратам (по убыванию)
        std::sort(reports.begin(), reports.end(), [](const ClientActivityReport& a, const ClientActivityReport& b) {
            return a.totalSpent > b.totalSpent;
        });
        
        // Ограничиваем количество результатов
        if (reports.size() > limit) {
            reports.resize(limit);
        }
        
        return reports;
    }
    
    std::vector<InventoryReport> generateInventoryReport() {
        std::vector<InventoryReport> reports;
        
        // Инициализируем отчеты для всех статусов
        std::map<MediaStatus, InventoryReport> statusReports;
        
        std::vector<Media> allMedia = mediaManager->getAllMedia();
        
        for (const auto& media : allMedia) {
            InventoryReport& report = statusReports[media.status];
            report.status = media.status;
            report.count++;
            report.totalValue += media.fullValue;
            
            std::string detail = std::to_string(media.inventoryNumber) + ": " + media.title + 
                               " (" + media.typeToString() + ")";
            report.details.push_back(detail);
        }
        
        for (auto& pair : statusReports) {
            reports.push_back(pair.second);
        }
        
        return reports;
    }
    
    std::vector<OverdueReport> generateOverdueReport() {
        std::vector<OverdueReport> reports;
        
        std::vector<Rental> overdueRentals = rentalManager->getOverdueRentals();
        
        for (const auto& rental : overdueRentals) {
            Client* client = clientManager->findClientById(rental.clientId);
            if (client) {
                OverdueReport report;
                report.rentalId = rental.rentalId;
                report.clientId = rental.clientId;
                report.clientName = client->getFullName();
                report.daysOverdue = rental.getDaysOverdue();
                report.currentFine = rental.calculateOverdueFine();
                report.issueDate = rental.issueDate.substr(0, 10);
                
                for (const auto& media : rental.rentedMedia) {
                    report.mediaNumbers.push_back(media.inventoryNumber);
                }
                
                reports.push_back(report);
            }
        }
        
        return reports;
    }
    
    void printFinancialReport(const FinancialReport& report) {
        std::cout << "\n=== ФИНАНСОВЫЙ ОТЧЕТ ===" << std::endl;
        std::cout << "Период: " << report.period << std::endl;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Доходы от проката: " << report.rentalIncome << " руб." << std::endl;
        std::cout << "Доходы от штрафов: " << report.fineIncome << " руб." << std::endl;
        std::cout << "Компенсации за ущерб: " << report.damageCompensation << " руб." << std::endl;
        std::cout << "Общий доход: " << report.totalIncome << " руб." << std::endl;
        std::cout << "Количество аренд: " << report.totalRentals << std::endl;
        std::cout << "Количество возвратов: " << report.totalReturns << std::endl;
        std::cout << "Средняя стоимость аренды: " << report.averageRentalCost << " руб." << std::endl;
        std::cout << std::endl;
    }
    
    void printPopularMediaReport(const std::vector<PopularMediaReport>& reports) {
        std::cout << "\n=== ТОП АРЕНДУЕМЫХ НОСИТЕЛЕЙ ===" << std::endl;
        std::cout << std::left << std::setw(10) << "Инв.№" 
                  << std::setw(30) << "Название" 
                  << std::setw(10) << "Аренды" 
                  << std::setw(15) << "Доход (руб)" 
                  << std::setw(15) << "Использование (%)" << std::endl;
        std::cout << std::string(80, '-') << std::endl;
        
        std::cout << std::fixed << std::setprecision(1);
        for (const auto& report : reports) {
            std::cout << std::setw(10) << report.inventoryNumber
                      << std::setw(30) << (report.title.length() > 25 ? report.title.substr(0, 25) + "..." : report.title)
                      << std::setw(10) << report.rentalCount
                      << std::setw(15) << std::setprecision(2) << report.totalRevenue
                      << std::setw(15) << report.utilizationRate << std::endl;
        }
        std::cout << std::endl;
    }
    
    void printClientActivityReport(const std::vector<ClientActivityReport>& reports) {
        std::cout << "\n=== АКТИВНОСТЬ КЛИЕНТОВ ===" << std::endl;
        std::cout << std::left << std::setw(30) << "Клиент" 
                  << std::setw(8) << "Аренды" 
                  << std::setw(15) << "Потрачено" 
                  << std::setw(15) << "Средний чек" 
                  << std::setw(10) << "Просрочки" << std::endl;
        std::cout << std::string(78, '-') << std::endl;
        
        for (const auto& report : reports) {
            std::string name = report.clientName.length() > 25 ? report.clientName.substr(0, 25) + "..." : report.clientName;
            std::cout << std::setw(30) << name
                      << std::setw(8) << report.rentalCount
                      << std::setw(15) << std::fixed << std::setprecision(2) << report.totalSpent
                      << std::setw(15) << report.averageRentalCost
                      << std::setw(10) << report.overdueCount << std::endl;
        }
        std::cout << std::endl;
    }
    
    void printInventoryReport(const std::vector<InventoryReport>& reports) {
        std::cout << "\n=== ОТЧЕТ ПО СКЛАДУ ===" << std::endl;
        
        for (const auto& report : reports) {
            std::cout << "\nСтатус: " << 
                (report.status == MediaStatus::AVAILABLE ? "Доступен" :
                 report.status == MediaStatus::RENTED ? "Арендован" :
                 report.status == MediaStatus::UNDER_RESTAURATION ? "На реставрации" : "Списан")
                      << " (Количество: " << report.count << ", Стоимость: " 
                      << std::fixed << std::setprecision(2) << report.totalValue << " руб.)" << std::endl;
            
            std::cout << "Детали:" << std::endl;
            for (size_t i = 0; i < std::min(report.details.size(), size_t(10)); ++i) {
                std::cout << "  " << report.details[i] << std::endl;
            }
            if (report.details.size() > 10) {
                std::cout << "  ... и еще " << (report.details.size() - 10) << " позиций" << std::endl;
            }
        }
        std::cout << std::endl;
    }
    
    void printOverdueReport(const std::vector<OverdueReport>& reports) {
        std::cout << "\n=== ПРОСРОЧЕННЫЕ АРЕНДЫ ===" << std::endl;
        if (reports.empty()) {
            std::cout << "Просроченных аренд нет." << std::endl;
        } else {
            std::cout << std::left << std::setw(6) << "ID" 
                      << std::setw(30) << "Клиент" 
                      << std::setw(15) << "Инвентарные №" 
                      << std::setw(12) << "Просрочка"
                      << std::setw(12) << "Штраф" << std::endl;
            std::cout << std::string(85, '-') << std::endl;
            
            for (const auto& report : reports) {
                std::cout << std::setw(6) << report.rentalId
                          << std::setw(30) << (report.clientName.length() > 25 ? report.clientName.substr(0, 25) + "..." : report.clientName);
                
                std::string mediaList;
                for (size_t i = 0; i < std::min(report.mediaNumbers.size(), size_t(3)); ++i) {
                    mediaList += std::to_string(report.mediaNumbers[i]);
                    if (i < std::min(report.mediaNumbers.size(), size_t(3)) - 1) mediaList += ", ";
                }
                if (report.mediaNumbers.size() > 3) mediaList += "...";
                
                std::cout << std::setw(15) << mediaList
                          << std::setw(12) << report.daysOverdue
                          << std::fixed << std::setprecision(2) << std::setw(12) << report.currentFine << std::endl;
            }
        }
        std::cout << std::endl;
    }
    
    void saveReport(const std::string& reportType, const std::string& content) {
        std::lock_guard<std::mutex> lock(reportsMutex);
        std::string timestamp = DateUtils::getCurrentDateTime();
        std::string reportEntry = timestamp + " [" + reportType + "] " + content;
        FileUtils::appendLine(reportsFile, reportEntry);
    }
    
    std::vector<std::string> getSavedReports() {
        std::lock_guard<std::mutex> lock(reportsMutex);
        return FileUtils::readLines(reportsFile);
    }
};

#endif // REPORTS_H