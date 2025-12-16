#ifndef CLIENT_MANAGEMENT_H
#define CLIENT_MANAGEMENT_H

#include "utils.h"
#include <map>
#include <mutex>
#include <set>

enum class ClientStatus {
    ACTIVE,
    BLACKLISTED
};

class Client {
public:
    int clientId;
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string birthDate;
    std::string phone;
    std::string email;
    std::string passport;
    std::string address;
    double depositBalance;
    int registrationDate;
    ClientStatus status;
    std::string blacklistReason;
    int bonuses;
    
    Client() : clientId(0), depositBalance(0.0), registrationDate(0), 
               status(ClientStatus::ACTIVE), bonuses(0) {}
    
    Client(int id, const std::string& firstName, const std::string& lastName,
           const std::string& middleName, const std::string& birthDate,
           const std::string& phone, const std::string& email,
           const std::string& passport, const std::string& address)
        : clientId(id), firstName(firstName), lastName(lastName),
          middleName(middleName), birthDate(birthDate), phone(phone),
          email(email), passport(passport), address(address),
          depositBalance(0.0), registrationDate(std::time(nullptr)),
          status(ClientStatus::ACTIVE), blacklistReason(""), bonuses(0) {}
    
    std::string getFullName() const {
        return lastName + " " + firstName + " " + middleName;
    }
    
    std::string statusToString() const {
        switch (status) {
            case ClientStatus::ACTIVE: return "Активен";
            case ClientStatus::BLACKLISTED: return "В черном списке";
            default: return "Неизвестно";
        }
    }
    
    std::string toString() const {
        std::stringstream ss;
        ss << clientId << "|" << firstName << "|" << lastName << "|" << middleName << "|"
           << birthDate << "|" << phone << "|" << email << "|" << passport << "|"
           << address << "|" << depositBalance << "|" << registrationDate << "|"
           << static_cast<int>(status) << "|" << blacklistReason << "|" << bonuses;
        return ss.str();
    }
    
    static Client fromString(const std::string& str) {
        Client client;
        std::vector<std::string> parts = StringUtils::split(str, '|');
        if (parts.size() >= 14) {
            client.clientId = std::stoi(parts[0]);
            client.firstName = parts[1];
            client.lastName = parts[2];
            client.middleName = parts[3];
            client.birthDate = parts[4];
            client.phone = parts[5];
            client.email = parts[6];
            client.passport = parts[7];
            client.address = parts[8];
            client.depositBalance = std::stod(parts[9]);
            client.registrationDate = std::stoi(parts[10]);
            client.status = static_cast<ClientStatus>(std::stoi(parts[11]));
            client.blacklistReason = parts[12];
            client.bonuses = std::stoi(parts[13]);
        }
        return client;
    }
    
    bool canRent() const {
        return status == ClientStatus::ACTIVE;
    }
    
    void addToBlacklist(const std::string& reason) {
        status = ClientStatus::BLACKLISTED;
        blacklistReason = reason;
    }
    
    void removeFromBlacklist() {
        status = ClientStatus::ACTIVE;
        blacklistReason = "";
    }
    
    void addBonuses(int amount) {
        bonuses += amount;
    }
    
    void useBonuses(int amount) {
        bonuses = std::max(0, bonuses - amount);
    }
};

class ClientManager {
private:
    std::map<int, Client> clients;
    std::map<std::string, int> phoneToClientId;
    std::map<std::string, int> passportToClientId;
    std::string clientsFile;
    std::mutex clientsMutex;
    int nextClientId;
    
public:
    ClientManager(const std::string& clientsFile = "data/clients.txt")
        : clientsFile(clientsFile), nextClientId(1) {
        FileUtils::ensureFileExists(clientsFile);
        loadClients();
    }
    
    bool addClient(const std::string& firstName, const std::string& lastName,
                  const std::string& middleName, const std::string& birthDate,
                  const std::string& phone, const std::string& email,
                  const std::string& passport, const std::string& address) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        // Проверяем уникальность телефона и паспорта
        if (phoneToClientId.find(phone) != phoneToClientId.end() ||
            passportToClientId.find(passport) != passportToClientId.end()) {
            return false;
        }
        
        Client newClient(nextClientId++, firstName, lastName, middleName, birthDate,
                        phone, email, passport, address);
        
        clients[newClient.clientId] = newClient;
        phoneToClientId[phone] = newClient.clientId;
        passportToClientId[passport] = newClient.clientId;
        
        saveClients();
        return true;
    }
    
    bool updateClient(int clientId, const std::string* firstName = nullptr,
                     const std::string* lastName = nullptr,
                     const std::string* middleName = nullptr,
                     const std::string* birthDate = nullptr,
                     const std::string* phone = nullptr,
                     const std::string* email = nullptr,
                     const std::string* passport = nullptr,
                     const std::string* address = nullptr) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        auto it = clients.find(clientId);
        if (it == clients.end()) {
            return false;
        }
        
        Client& client = it->second;
        std::string oldPhone = client.phone;
        std::string oldPassport = client.passport;
        
        if (firstName) client.firstName = *firstName;
        if (lastName) client.lastName = *lastName;
        if (middleName) client.middleName = *middleName;
        if (birthDate) client.birthDate = *birthDate;
        if (phone) {
            // Проверяем уникальность нового телефона
            if (phoneToClientId.find(*phone) != phoneToClientId.end() && *phone != oldPhone) {
                return false;
            }
            phoneToClientId.erase(oldPhone);
            phoneToClientId[*phone] = clientId;
            client.phone = *phone;
        }
        if (email) client.email = *email;
        if (passport) {
            // Проверяем уникальность нового паспорта
            if (passportToClientId.find(*passport) != passportToClientId.end() && *passport != oldPassport) {
                return false;
            }
            passportToClientId.erase(oldPassport);
            passportToClientId[*passport] = clientId;
            client.passport = *passport;
        }
        if (address) client.address = *address;
        
        saveClients();
        return true;
    }
    
    Client* findClientByPhone(const std::string& phone) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        auto it = phoneToClientId.find(phone);
        return (it != phoneToClientId.end()) ? &clients[it->second] : nullptr;
    }
    
    Client* findClientByPassport(const std::string& passport) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        auto it = passportToClientId.find(passport);
        return (it != passportToClientId.end()) ? &clients[it->second] : nullptr;
    }
    
    Client* findClientById(int clientId) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        auto it = clients.find(clientId);
        return (it != clients.end()) ? &it->second : nullptr;
    }
    
    std::vector<Client> searchClients(const std::string& searchTerm = "") {
        std::lock_guard<std::mutex> lock(clientsMutex);
        std::vector<Client> result;
        
        std::string lowerSearchTerm = StringUtils::toLower(searchTerm);
        
        for (const auto& pair : clients) {
            const Client& client = pair.second;
            
            if (searchTerm.empty() ||
                StringUtils::toLower(client.getFullName()).find(lowerSearchTerm) != std::string::npos ||
                StringUtils::toLower(client.phone).find(lowerSearchTerm) != std::string::npos ||
                StringUtils::toLower(client.passport).find(lowerSearchTerm) != std::string::npos) {
                result.push_back(client);
            }
        }
        
        return result;
    }
    
    bool blockClient(int clientId, const std::string& reason) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        auto it = clients.find(clientId);
        if (it == clients.end()) {
            return false;
        }
        
        it->second.addToBlacklist(reason);
        saveClients();
        return true;
    }
    
    bool unblockClient(int clientId) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        auto it = clients.find(clientId);
        if (it == clients.end()) {
            return false;
        }
        
        it->second.removeFromBlacklist();
        saveClients();
        return true;
    }
    
    bool addDeposit(int clientId, double amount) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        auto it = clients.find(clientId);
        if (it == clients.end()) {
            return false;
        }
        
        it->second.depositBalance += amount;
        saveClients();
        return true;
    }
    
    bool withdrawDeposit(int clientId, double amount) {
        std::lock_guard<std::mutex> lock(clientsMutex);
        
        auto it = clients.find(clientId);
        if (it == clients.end() || it->second.depositBalance < amount) {
            return false;
        }
        
        it->second.depositBalance -= amount;
        saveClients();
        return true;
    }
    
    std::vector<Client> getBlacklistedClients() {
        std::lock_guard<std::mutex> lock(clientsMutex);
        std::vector<Client> result;
        
        for (const auto& pair : clients) {
            if (pair.second.status == ClientStatus::BLACKLISTED) {
                result.push_back(pair.second);
            }
        }
        
        return result;
    }
    
    std::vector<Client> getAllClients() {
        std::lock_guard<std::mutex> lock(clientsMutex);
        std::vector<Client> result;
        
        for (const auto& pair : clients) {
            result.push_back(pair.second);
        }
        
        return result;
    }
    
    int getClientCount() {
        std::lock_guard<std::mutex> lock(clientsMutex);
        return clients.size();
    }
    
private:
    void loadClients() {
        std::vector<std::string> lines = FileUtils::readLines(clientsFile);
        nextClientId = 1;
        
        for (const auto& line : lines) {
            if (!line.empty()) {
                Client client = Client::fromString(line);
                clients[client.clientId] = client;
                phoneToClientId[client.phone] = client.clientId;
                passportToClientId[client.passport] = client.clientId;
                nextClientId = std::max(nextClientId, client.clientId + 1);
            }
        }
    }
    
    void saveClients() {
        std::vector<std::string> lines;
        for (const auto& pair : clients) {
            lines.push_back(pair.second.toString());
        }
        FileUtils::writeLines(clientsFile, lines);
    }
};

#endif // CLIENT_MANAGEMENT_H