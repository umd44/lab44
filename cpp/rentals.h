#ifndef RENTAL_MANAGEMENT_H
#define RENTAL_MANAGEMENT_H

#include "utils.h"
#include "user_management.h"
#include "clients.h"
#include "media.h"
#include <map>
#include <mutex>
#include <set>
#include <queue>

enum class RentalStatus {
    ACTIVE,
    COMPLETED,
    OVERDUE
};

enum class ReturnCondition {
    GOOD,
    MINOR_DAMAGE,
    MAJOR_DAMAGE,
    LOST
};

struct RentedMedia {
    int inventoryNumber;
    double rentalRate;
    double fullValue;
    ReturnCondition condition;
    
    RentedMedia() : inventoryNumber(0), rentalRate(0.0), fullValue(0.0), 
                   condition(ReturnCondition::GOOD) {}
    
    RentedMedia(int invNum, double rate, double value)
        : inventoryNumber(invNum), rentalRate(rate), fullValue(value),
          condition(ReturnCondition::GOOD) {}
};

class Rental {
public:
    int rentalId;
    int clientId;
    int issuedByUserId;
    int returnedByUserId;
    std::string issueDate;
    std::string plannedReturnDate;
    std::string actualReturnDate;
    std::vector<RentedMedia> rentedMedia;
    double depositAmount;
    double rentalCost;
    double overdueFine;
    double damageCompensation;
    RentalStatus status;
    std::string notes;
    
    Rental() : rentalId(0), clientId(0), issuedByUserId(0), returnedByUserId(0),
              depositAmount(0.0), rentalCost(0.0), overdueFine(0.0), 
              damageCompensation(0.0), status(RentalStatus::ACTIVE) {
        issueDate = DateUtils::getCurrentDateTime();
        plannedReturnDate = "";
        actualReturnDate = "";
    }
    
    Rental(int id, int clientId, int userId, int rentalDays)
        : rentalId(id), clientId(clientId), issuedByUserId(userId), returnedByUserId(0),
          depositAmount(0.0), rentalCost(0.0), overdueFine(0.0),
          damageCompensation(0.0), status(RentalStatus::ACTIVE) {
        issueDate = DateUtils::getCurrentDateTime();
        plannedReturnDate = calculatePlannedReturnDate(rentalDays);
        actualReturnDate = "";
    }
    
    std::string statusToString() const {
        switch (status) {
            case RentalStatus::ACTIVE: return "Активна";
            case RentalStatus::COMPLETED: return "Завершена";
            case RentalStatus::OVERDUE: return "Просрочена";
            default: return "Неизвестно";
        }
    }
    
    std::string conditionToString(ReturnCondition condition) const {
        switch (condition) {
            case ReturnCondition::GOOD: return "Без повреждений";
            case ReturnCondition::MINOR_DAMAGE: return "Незначительные повреждения";
            case ReturnCondition::MAJOR_DAMAGE: return "Критические повреждения";
            case ReturnCondition::LOST: return "Утерян";
            default: return "Неизвестно";
        }
    }
    
    bool isOverdue() const {
        if (status != RentalStatus::ACTIVE) return false;
        std::string currentDate = DateUtils::getCurrentDate();
        return currentDate > plannedReturnDate;
    }
    
    int getDaysOverdue() const {
        if (!isOverdue()) return 0;
        return DateUtils::calculateDaysDifference(plannedReturnDate, DateUtils::getCurrentDate());
    }
    
    double calculateOverdueFine() const {
        int daysOverdue = getDaysOverdue();
        if (daysOverdue <= 0) return 0.0;
        
        double maxFineRate = 0.0;
        for (const auto& media : rentedMedia) {
            maxFineRate = std::max(maxFineRate, media.rentalRate);
        }
        
        return maxFineRate * 2.0 * daysOverdue; // Формула: (Тариф × 2) × Дни
    }
    
    double getTotalReturnAmount() const {
        return depositAmount - overdueFine - damageCompensation;
    }
    
    void addMedia(const RentedMedia& media) {
        rentedMedia.push_back(media);
        depositAmount += media.fullValue;
        rentalCost += media.rentalRate; // Будет пересчитан с учетом дней
    }
    
    void setRentalCost(double cost) {
        rentalCost = cost;
    }
    
    void setReturnedByUser(int userId) {
        returnedByUserId = userId;
        actualReturnDate = DateUtils::getCurrentDateTime();
    }
    
    void finalizeReturn(double fine, double compensation) {
        overdueFine = fine;
        damageCompensation = compensation;
        status = RentalStatus::COMPLETED;
        setReturnedByUser(returnedByUserId);
    }
    
    std::string toString() const {
        std::stringstream ss;
        ss << rentalId << "|" << clientId << "|" << issuedByUserId << "|" 
           << returnedByUserId << "|" << issueDate << "|" << plannedReturnDate << "|"
           << actualReturnDate << "|" << depositAmount << "|" << rentalCost << "|"
           << overdueFine << "|" << damageCompensation << "|" 
           << static_cast<int>(status) << "|" << notes << "|";
        
        // Сохраняем информацию об арендованных носителях
        for (size_t i = 0; i < rentedMedia.size(); ++i) {
            ss << rentedMedia[i].inventoryNumber << "," 
               << rentedMedia[i].rentalRate << ","
               << rentedMedia[i].fullValue << ","
               << static_cast<int>(rentedMedia[i].condition);
            if (i < rentedMedia.size() - 1) ss << ";";
        }
        
        return ss.str();
    }
    
    static Rental fromString(const std::string& str) {
        Rental rental;
        std::vector<std::string> parts = StringUtils::split(str, '|');
        if (parts.size() >= 14) {
            rental.rentalId = std::stoi(parts[0]);
            rental.clientId = std::stoi(parts[1]);
            rental.issuedByUserId = std::stoi(parts[2]);
            rental.returnedByUserId = std::stoi(parts[3]);
            rental.issueDate = parts[4];
            rental.plannedReturnDate = parts[5];
            rental.actualReturnDate = parts[6];
            rental.depositAmount = std::stod(parts[7]);
            rental.rentalCost = std::stod(parts[8]);
            rental.overdueFine = std::stod(parts[9]);
            rental.damageCompensation = std::stod(parts[10]);
            rental.status = static_cast<RentalStatus>(std::stoi(parts[11]));
            rental.notes = parts[12];
            
            // Парсим информацию об арендованных носителях
            if (parts.size() > 13 && !parts[13].empty()) {
                std::vector<std::string> mediaParts = StringUtils::split(parts[13], ';');
                for (const auto& mediaStr : mediaParts) {
                    std::vector<std::string> mediaData = StringUtils::split(mediaStr, ',');
                    if (mediaData.size() >= 4) {
                        RentedMedia media;
                        media.inventoryNumber = std::stoi(mediaData[0]);
                        media.rentalRate = std::stod(mediaData[1]);
                        media.fullValue = std::stod(mediaData[2]);
                        media.condition = static_cast<ReturnCondition>(std::stoi(mediaData[3]));
                        rental.rentedMedia.push_back(media);
                    }
                }
            }
        }
        return rental;
    }
    
private:
    std::string calculatePlannedReturnDate(int days) {
        // Простая функция для добавления дней к текущей дате
        // В реальной системе здесь была бы более сложная логика работы с датами
        time_t now = time(nullptr);
        struct tm* tstruct = localtime(&now);
        tstruct->tm_mday += days;
        mktime(tstruct); // Нормализуем дату
        
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", tstruct);
        return std::string(buf);
    }
};

class RentalManager {
private:
    std::map<int, Rental> rentals;
    std::map<int, std::set<int>> clientRentals; // clientId -> rentalIds
    std::map<int, int> mediaRental; // inventoryNumber -> rentalId
    std::string rentalsFile;
    std::mutex rentalsMutex;
    int nextRentalId;
    
public:
    RentalManager(const std::string& rentalsFile = "data/rentals.txt")
        : rentalsFile(rentalsFile), nextRentalId(1) {
        FileUtils::ensureFileExists(rentalsFile);
        loadRentals();
    }
    
    int createRental(int clientId, int userId, int rentalDays) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        
        Rental newRental(nextRentalId++, clientId, userId, rentalDays);
        rentals[newRental.rentalId] = newRental;
        clientRentals[clientId].insert(newRental.rentalId);
        
        saveRentals();
        return newRental.rentalId;
    }
    
    bool addMediaToRental(int rentalId, int inventoryNumber, double rentalRate, double fullValue) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        
        auto rentalIt = rentals.find(rentalId);
        if (rentalIt == rentals.end()) return false;
        
        // Проверяем, что носитель не арендован
        if (mediaRental.find(inventoryNumber) != mediaRental.end()) return false;
        
        RentedMedia media(inventoryNumber, rentalRate, fullValue);
        rentalIt->second.addMedia(media);
        mediaRental[inventoryNumber] = rentalId;
        
        saveRentals();
        return true;
    }
    
    bool finalizeRentalCost(int rentalId, double cost) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        
        auto it = rentals.find(rentalId);
        if (it == rentals.end()) return false;
        
        it->second.setRentalCost(cost);
        saveRentals();
        return true;
    }
    
    Rental* findRentalById(int rentalId) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        auto it = rentals.find(rentalId);
        return (it != rentals.end()) ? &it->second : nullptr;
    }
    
    Rental* findRentalByMedia(int inventoryNumber) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        auto it = mediaRental.find(inventoryNumber);
        if (it != mediaRental.end()) {
            return findRentalById(it->second);
        }
        return nullptr;
    }
    
    std::vector<Rental> getClientRentals(int clientId) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        std::vector<Rental> result;
        
        auto it = clientRentals.find(clientId);
        if (it != clientRentals.end()) {
            for (int rentalId : it->second) {
                auto rentalIt = rentals.find(rentalId);
                if (rentalIt != rentals.end()) {
                    result.push_back(rentalIt->second);
                }
            }
        }
        
        return result;
    }
    
    std::vector<Rental> getActiveRentals() {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        std::vector<Rental> result;
        
        for (const auto& pair : rentals) {
            if (pair.second.status == RentalStatus::ACTIVE) {
                result.push_back(pair.second);
            }
        }
        
        return result;
    }
    
    std::vector<Rental> getOverdueRentals() {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        std::vector<Rental> result;
        
        for (const auto& pair : rentals) {
            if (pair.second.status == RentalStatus::ACTIVE && pair.second.isOverdue()) {
                result.push_back(pair.second);
            }
        }
        
        return result;
    }
    
    bool processReturn(int rentalId, int userId, 
                      const std::map<int, ReturnCondition>& mediaConditions,
                      double damageCompensation) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        
        auto it = rentals.find(rentalId);
        if (it == rentals.end()) return false;
        
        Rental& rental = it->second;
        
        // Устанавливаем состояние для каждого носителя
        for (auto& media : rental.rentedMedia) {
            auto condIt = mediaConditions.find(media.inventoryNumber);
            if (condIt != mediaConditions.end()) {
                media.condition = condIt->second;
            }
        }
        
        // Вычисляем штраф за просрочку
        double overdueFine = rental.calculateOverdueFine();
        
        // Завершаем аренду
        rental.finalizeReturn(overdueFine, damageCompensation);
        rental.setReturnedByUser(userId);
        
        // Освобождаем носители
        for (const auto& media : rental.rentedMedia) {
            mediaRental.erase(media.inventoryNumber);
        }
        
        saveRentals();
        return true;
    }
    
    void updateOverdueStatuses() {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        
        for (auto& pair : rentals) {
            if (pair.second.status == RentalStatus::ACTIVE && pair.second.isOverdue()) {
                pair.second.status = RentalStatus::OVERDUE;
            }
        }
        
        saveRentals();
    }
    
    std::vector<Rental> getRentalsByDateRange(const std::string& startDate, const std::string& endDate) {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        std::vector<Rental> result;
        
        for (const auto& pair : rentals) {
            const Rental& rental = pair.second;
            if (rental.issueDate >= startDate && rental.issueDate <= endDate + " 23:59:59") {
                result.push_back(rental);
            }
        }
        
        return result;
    }
    
    int getTotalActiveRentals() {
        return getActiveRentals().size();
    }
    
    int getTotalOverdueRentals() {
        return getOverdueRentals().size();
    }
    
    double getTotalRevenue() {
        std::lock_guard<std::mutex> lock(rentalsMutex);
        double total = 0.0;
        
        for (const auto& pair : rentals) {
            if (pair.second.status == RentalStatus::COMPLETED) {
                total += pair.second.rentalCost + pair.second.overdueFine;
            }
        }
        
        return total;
    }
    
private:
    void loadRentals() {
        std::vector<std::string> lines = FileUtils::readLines(rentalsFile);
        nextRentalId = 1;
        
        for (const auto& line : lines) {
            if (!line.empty()) {
                Rental rental = Rental::fromString(line);
                rentals[rental.rentalId] = rental;
                clientRentals[rental.clientId].insert(rental.rentalId);
                
                // Обновляем карту арендованных носителей
                for (const auto& media : rental.rentedMedia) {
                    if (rental.status == RentalStatus::ACTIVE) {
                        mediaRental[media.inventoryNumber] = rental.rentalId;
                    }
                }
                
                nextRentalId = std::max(nextRentalId, rental.rentalId + 1);
            }
        }
    }
    
    void saveRentals() {
        std::vector<std::string> lines;
        for (const auto& pair : rentals) {
            lines.push_back(pair.second.toString());
        }
        FileUtils::writeLines(rentalsFile, lines);
    }
};

#endif // RENTAL_MANAGEMENT_H