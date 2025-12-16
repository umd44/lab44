#ifndef USER_MANAGEMENT_H
#define USER_MANAGEMENT_H

#include "utils.h"
#include <map>
#include <mutex>

enum class UserRole {
    OPERATOR,
    SENIOR_OPERATOR,
    ADMIN
};

class User {
public:
    int id;
    std::string username;
    std::string password;
    std::string fullName;
    UserRole role;
    bool isActive;
    std::string createdDate;
    std::string lastLoginDate;
    
    User() : id(0), role(UserRole::OPERATOR), isActive(true) {}
    
    User(int id, const std::string& username, const std::string& password, 
         const std::string& fullName, UserRole role)
        : id(id), username(username), password(password), 
          fullName(fullName), role(role), isActive(true), 
          createdDate(DateUtils::getCurrentDate()), 
          lastLoginDate("") {}
    
    std::string roleToString() const {
        switch (role) {
            case UserRole::OPERATOR: return "Оператор";
            case UserRole::SENIOR_OPERATOR: return "Старший оператор";
            case UserRole::ADMIN: return "Администратор";
            default: return "Неизвестно";
        }
    }
    
    std::string toString() const {
        std::stringstream ss;
        ss << id << "|" << username << "|" << password << "|" << fullName 
           << "|" << static_cast<int>(role) << "|" << isActive 
           << "|" << createdDate << "|" << lastLoginDate;
        return ss.str();
    }
    
    static User fromString(const std::string& str) {
        User user;
        std::vector<std::string> parts = StringUtils::split(str, '|');
        if (parts.size() >= 8) {
            user.id = std::stoi(parts[0]);
            user.username = parts[1];
            user.password = parts[2];
            user.fullName = parts[3];
            user.role = static_cast<UserRole>(std::stoi(parts[4]));
            user.isActive = parts[5] == "1";
            user.createdDate = parts[6];
            user.lastLoginDate = parts[7];
        }
        return user;
    }
};

class UserManager {
private:
    std::map<int, User> users;
    std::map<std::string, int> usernameToId;
    std::string usersFile;
    std::mutex usersMutex;
    int nextId;
    
public:
    UserManager(const std::string& usersFile = "data/users.txt") 
        : usersFile(usersFile), nextId(1) {
        FileUtils::ensureFileExists(usersFile);
        loadUsers();
        initializeDefaultUsers();
    }
    
    bool login(const std::string& username, const std::string& password, User& loggedInUser) {
        std::lock_guard<std::mutex> lock(usersMutex);
        
        auto it = usernameToId.find(username);
        if (it != usernameToId.end()) {
            int userId = it->second;
            User& user = users[userId];
            
            if (user.isActive && user.password == password) {
                user.lastLoginDate = DateUtils::getCurrentDateTime();
                saveUsers();
                loggedInUser = user;
                return true;
            }
        }
        return false;
    }
    
    bool addUser(const std::string& username, const std::string& password,
                 const std::string& fullName, UserRole role) {
        std::lock_guard<std::mutex> lock(usersMutex);
        
        // Проверяем уникальность имени пользователя
        if (usernameToId.find(username) != usernameToId.end()) {
            return false;
        }
        
        User user(nextId++, username, password, fullName, role);
        users[user.id] = user;
        usernameToId[username] = user.id;
        
        saveUsers();
        return true;
    }
    
    bool updateUser(int userId, const std::string* password = nullptr,
                    const std::string* fullName = nullptr,
                    UserRole* role = nullptr, bool* isActive = nullptr) {
        std::lock_guard<std::mutex> lock(usersMutex);
        
        auto it = users.find(userId);
        if (it == users.end()) {
            return false;
        }
        
        User& user = it->second;
        if (password) user.password = *password;
        if (fullName) user.fullName = *fullName;
        if (role) user.role = *role;
        if (isActive) user.isActive = *isActive;
        
        saveUsers();
        return true;
    }
    
    bool deleteUser(int userId) {
        std::lock_guard<std::mutex> lock(usersMutex);
        
        auto it = users.find(userId);
        if (it == users.end()) {
            return false;
        }
        
        usernameToId.erase(it->second.username);
        users.erase(it);
        
        saveUsers();
        return true;
    }
    
    User getUserById(int userId) {
        std::lock_guard<std::mutex> lock(usersMutex);
        return users.count(userId) ? users[userId] : User();
    }
    
    std::vector<User> getAllUsers() {
        std::lock_guard<std::mutex> lock(usersMutex);
        std::vector<User> result;
        for (const auto& pair : users) {
            result.push_back(pair.second);
        }
        return result;
    }
    
    bool hasPermission(const User& user, UserRole requiredRole) {
        return static_cast<int>(user.role) >= static_cast<int>(requiredRole);
    }
    
private:
    void loadUsers() {
        std::vector<std::string> lines = FileUtils::readLines(usersFile);
        nextId = 1;
        
        for (const auto& line : lines) {
            if (!line.empty()) {
                User user = User::fromString(line);
                users[user.id] = user;
                usernameToId[user.username] = user.id;
                nextId = std::max(nextId, user.id + 1);
            }
        }
    }
    
    void saveUsers() {
        std::vector<std::string> lines;
        for (const auto& pair : users) {
            lines.push_back(pair.second.toString());
        }
        FileUtils::writeLines(usersFile, lines);
    }
    
    void initializeDefaultUsers() {
        if (users.empty()) {
            addUser("admin", "admin123", "Администратор системы", UserRole::ADMIN);
            addUser("senior", "senior123", "Старший оператор", UserRole::SENIOR_OPERATOR);
            addUser("operator", "operator123", "Оператор", UserRole::OPERATOR);
        }
    }
};

#endif // USER_MANAGEMENT_H