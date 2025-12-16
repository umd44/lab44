#ifndef VIDEO_RENTAL_SYSTEM_UTILS_H
#define VIDEO_RENTAL_SYSTEM_UTILS_H

#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <algorithm>

class DateUtils {
public:
    static std::string getCurrentDateTime() {
        time_t now = time(0);
        char buf[80];
        struct tm tstruct = *localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
        return std::string(buf);
    }
    
    static std::string getCurrentDate() {
        time_t now = time(0);
        char buf[20];
        struct tm tstruct = *localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
        return std::string(buf);
    }
    
    static int calculateDaysDifference(const std::string& date1, const std::string& date2) {
        // Простое вычисление разности дат в формате YYYY-MM-DD
        std::tm t1{}, t2{};
        std::istringstream ss1(date1);
        std::istringstream ss2(date2);
        ss1 >> std::get_time(&t1, "%Y-%m-%d");
        ss2 >> std::get_time(&t2, "%Y-%m-%d");
        
        std::time_t time1 = std::mktime(&t1);
        std::time_t time2 = std::mktime(&t2);
        
        return static_cast<int>((time2 - time1) / (60 * 60 * 24));
    }
};

class FileUtils {
public:
    static bool fileExists(const std::string& filename) {
        std::ifstream file(filename);
        return file.good();
    }
    
    static void ensureFileExists(const std::string& filename) {
        if (!fileExists(filename)) {
            std::ofstream file(filename);
            file.close();
        }
    }
    
    static std::vector<std::string> readLines(const std::string& filename) {
        std::vector<std::string> lines;
        std::ifstream file(filename);
        std::string line;
        
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        return lines;
    }
    
    static void writeLines(const std::string& filename, const std::vector<std::string>& lines) {
        std::ofstream file(filename);
        for (const auto& line : lines) {
            file << line << "\n";
        }
    }
    
    static void appendLine(const std::string& filename, const std::string& line) {
        std::ofstream file(filename, std::ios::app);
        file << line << "\n";
    }
};

class ValidationUtils {
public:
    static bool isValidPhone(const std::string& phone) {
        // Простая проверка формата телефона
        if (phone.length() < 10 || phone.length() > 15) return false;
        for (char c : phone) {
            if (!isdigit(c) && c != '+' && c != '-' && c != '(' && c != ')') {
                return false;
            }
        }
        return true;
    }
    
    static bool isValidEmail(const std::string& email) {
        // Простая проверка email
        size_t atPos = email.find('@');
        size_t dotPos = email.rfind('.');
        return atPos != std::string::npos && 
               dotPos != std::string::npos && 
               dotPos > atPos + 1 && 
               dotPos < email.length() - 1;
    }
    
    static bool isValidPassport(const std::string& passport) {
        // Проверка серии и номера паспорта РФ
        if (passport.length() != 10) return false;
        for (char c : passport) {
            if (!isdigit(c)) return false;
        }
        return true;
    }
};

class StringUtils {
public:
    static std::vector<std::string> split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        
        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }
    
    static std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\n\r");
        size_t end = str.find_last_not_of(" \t\n\r");
        
        if (start == std::string::npos) return "";
        return str.substr(start, end - start + 1);
    }
    
    static std::string toLower(const std::string& str) {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(), ::tolower);
        return result;
    }
};

#endif // VIDEO_RENTAL_SYSTEM_UTILS_H