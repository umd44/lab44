#ifndef MEDIA_MANAGEMENT_H
#define MEDIA_MANAGEMENT_H

#include "utils.h"
#include <map>
#include <mutex>
#include <set>

enum class MediaType {
    DVD,
    BLURAY,
    CONSOLE_PS4,
    CONSOLE_PS5,
    CONSOLE_XBOX_SERIES
};

enum class MediaGenre {
    ACTION,      // Боевик
    COMEDY,      // Комедия
    DRAMA,       // Драма
    SCIFI,       // Фантастика
    HORROR,      // Ужасы
    DETECTIVE,   // Детектив
    THRILLER,    // Триллер
    MELODRAMA,   // Мелодрама
    RPG,         // RPG (для игр)
    STRATEGY,    // Стратегия
    SHOOTER,     // Шутер
    RACING,      // Гонки
    SIMULATOR    // Симулятор
};

enum class AgeRating {
    ZERO_PLUS,
    SIX_PLUS,
    TWELVE_PLUS,
    SIXTEEN_PLUS,
    EIGHTEEN_PLUS
};

enum class MediaStatus {
    AVAILABLE,
    RENTED,
    UNDER_RESTAURATION,
    DISPOSED
};

class Media {
public:
    int inventoryNumber;      // Инвентарный номер
    std::string title;        // Название фильма/игры
    MediaType type;           // Тип носителя
    MediaGenre genre;         // Жанр
    int releaseYear;          // Год выпуска
    std::string director;     // Режиссер/Разработчик
    AgeRating ageRating;      // Возрастной рейтинг
    double rentalRate;        // Стоимость проката в сутки
    double fullValue;         // Полная стоимость носителя
    MediaStatus status;       // Статус
    std::string description;  // Описание/Сюжет
    std::string addedDate;    // Дата добавления
    
    Media() : inventoryNumber(0), type(MediaType::DVD), genre(MediaGenre::ACTION),
              releaseYear(2000), ageRating(AgeRating::ZERO_PLUS),
              rentalRate(0.0), fullValue(0.0), status(MediaStatus::AVAILABLE) {}
    
    Media(int invNumber, const std::string& title, MediaType type, MediaGenre genre,
          int year, const std::string& director, AgeRating rating, 
          double rental, double fullCost)
        : inventoryNumber(invNumber), title(title), type(type), genre(genre),
          releaseYear(year), director(director), ageRating(rating),
          rentalRate(rental), fullValue(fullCost), status(MediaStatus::AVAILABLE),
          description(""), addedDate(DateUtils::getCurrentDate()) {}
    
    std::string typeToString() const {
        switch (type) {
            case MediaType::DVD: return "DVD";
            case MediaType::BLURAY: return "Blu-ray";
            case MediaType::CONSOLE_PS4: return "PS4";
            case MediaType::CONSOLE_PS5: return "PS5";
            case MediaType::CONSOLE_XBOX_SERIES: return "Xbox";
            default: return "Неизвестно";
        }
    }
    
    std::string genreToString() const {
        switch (genre) {
            case MediaGenre::ACTION: return "Боевик";
            case MediaGenre::COMEDY: return "Комедия";
            case MediaGenre::DRAMA: return "Драма";
            case MediaGenre::SCIFI: return "Фантастика";
            case MediaGenre::HORROR: return "Ужасы";
            case MediaGenre::DETECTIVE: return "Детектив";
            case MediaGenre::THRILLER: return "Триллер";
            case MediaGenre::MELODRAMA: return "Мелодрама";
            case MediaGenre::RPG: return "RPG";
            case MediaGenre::STRATEGY: return "Стратегия";
            case MediaGenre::SHOOTER: return "Шутер";
            case MediaGenre::RACING: return "Гонки";
            case MediaGenre::SIMULATOR: return "Симулятор";
            default: return "Неизвестно";
        }
    }
    
    std::string ageRatingToString() const {
        switch (ageRating) {
            case AgeRating::ZERO_PLUS: return "0+";
            case AgeRating::SIX_PLUS: return "6+";
            case AgeRating::TWELVE_PLUS: return "12+";
            case AgeRating::SIXTEEN_PLUS: return "16+";
            case AgeRating::EIGHTEEN_PLUS: return "18+";
            default: return "Неизвестно";
        }
    }
    
    std::string statusToString() const {
        switch (status) {
            case MediaStatus::AVAILABLE: return "Доступен";
            case MediaStatus::RENTED: return "Арендован";
            case MediaStatus::UNDER_RESTAURATION: return "На реставрации";
            case MediaStatus::DISPOSED: return "Списан";
            default: return "Неизвестно";
        }
    }
    
    std::string toString() const {
        std::stringstream ss;
        ss << inventoryNumber << "|" << title << "|" << static_cast<int>(type) << "|"
           << static_cast<int>(genre) << "|" << releaseYear << "|" << director << "|"
           << static_cast<int>(ageRating) << "|" << rentalRate << "|" << fullValue << "|"
           << static_cast<int>(status) << "|" << description << "|" << addedDate;
        return ss.str();
    }
    
    static Media fromString(const std::string& str) {
        Media media;
        std::vector<std::string> parts = StringUtils::split(str, '|');
        if (parts.size() >= 12) {
            media.inventoryNumber = std::stoi(parts[0]);
            media.title = parts[1];
            media.type = static_cast<MediaType>(std::stoi(parts[2]));
            media.genre = static_cast<MediaGenre>(std::stoi(parts[3]));
            media.releaseYear = std::stoi(parts[4]);
            media.director = parts[5];
            media.ageRating = static_cast<AgeRating>(std::stoi(parts[6]));
            media.rentalRate = std::stod(parts[7]);
            media.fullValue = std::stod(parts[8]);
            media.status = static_cast<MediaStatus>(std::stoi(parts[9]));
            media.description = parts[10];
            media.addedDate = parts[11];
        }
        return media;
    }
    
    bool isAvailableForRental() const {
        return status == MediaStatus::AVAILABLE;
    }
    
    void setStatus(MediaStatus newStatus) {
        status = newStatus;
    }
};

class MediaManager {
private:
    std::map<int, Media> media;
    std::string mediaFile;
    std::mutex mediaMutex;
    int nextInventoryNumber;
    
public:
    MediaManager(const std::string& mediaFile = "data/media.txt")
        : mediaFile(mediaFile), nextInventoryNumber(1) {
        FileUtils::ensureFileExists(mediaFile);
        loadMedia();
        initializeSampleData();
    }
    
    bool addMedia(const std::string& title, MediaType type, MediaGenre genre,
                  int year, const std::string& director, AgeRating rating,
                  double rental, double fullCost, const std::string& description = "") {
        std::lock_guard<std::mutex> lock(mediaMutex);
        
        Media newMedia(nextInventoryNumber++, title, type, genre, year, director,
                      rating, rental, fullCost);
        newMedia.description = description;
        
        media[newMedia.inventoryNumber] = newMedia;
        saveMedia();
        return true;
    }
    
    bool updateMedia(int inventoryNumber, const std::string* title = nullptr,
                    MediaType* type = nullptr, MediaGenre* genre = nullptr,
                    int* year = nullptr, const std::string* director = nullptr,
                    AgeRating* rating = nullptr, double* rental = nullptr,
                    double* fullCost = nullptr, MediaStatus* status = nullptr,
                    const std::string* description = nullptr) {
        std::lock_guard<std::mutex> lock(mediaMutex);
        
        auto it = media.find(inventoryNumber);
        if (it == media.end()) {
            return false;
        }
        
        Media& m = it->second;
        if (title) m.title = *title;
        if (type) m.type = *type;
        if (genre) m.genre = *genre;
        if (year) m.releaseYear = *year;
        if (director) m.director = *director;
        if (rating) m.ageRating = *rating;
        if (rental) m.rentalRate = *rental;
        if (fullCost) m.fullValue = *fullCost;
        if (status) m.status = *status;
        if (description) m.description = *description;
        
        saveMedia();
        return true;
    }
    
    bool deleteMedia(int inventoryNumber) {
        std::lock_guard<std::mutex> lock(mediaMutex);
        
        auto it = media.find(inventoryNumber);
        if (it == media.end()) {
            return false;
        }
        
        media.erase(it);
        saveMedia();
        return true;
    }
    
    Media getMediaByInventoryNumber(int inventoryNumber) {
        std::lock_guard<std::mutex> lock(mediaMutex);
        return media.count(inventoryNumber) ? media[inventoryNumber] : Media();
    }
    
    std::vector<Media> searchMedia(const std::string& title = "", 
                                  MediaType* type = nullptr,
                                  MediaGenre* genre = nullptr,
                                  int* yearFrom = nullptr, int* yearTo = nullptr,
                                  AgeRating* rating = nullptr,
                                  MediaStatus* status = nullptr) {
        std::lock_guard<std::mutex> lock(mediaMutex);
        std::vector<Media> result;
        
        for (const auto& pair : media) {
            const Media& m = pair.second;
            
            // Фильтрация по названию (частичное совпадение)
            if (!title.empty() && StringUtils::toLower(m.title).find(StringUtils::toLower(title)) == std::string::npos) {
                continue;
            }
            
            if (type && m.type != *type) continue;
            if (genre && m.genre != *genre) continue;
            if (yearFrom && m.releaseYear < *yearFrom) continue;
            if (yearTo && m.releaseYear > *yearTo) continue;
            if (rating && m.ageRating != *rating) continue;
            if (status && m.status != *status) continue;
            
            result.push_back(m);
        }
        
        return result;
    }
    
    std::vector<Media> getAvailableMedia() {
        std::lock_guard<std::mutex> lock(mediaMutex);
        std::vector<Media> result;
        
        for (const auto& pair : media) {
            if (pair.second.isAvailableForRental()) {
                result.push_back(pair.second);
            }
        }
        
        return result;
    }
    
    std::vector<Media> getAllMedia() {
        std::lock_guard<std::mutex> lock(mediaMutex);
        std::vector<Media> result;
        
        for (const auto& pair : media) {
            result.push_back(pair.second);
        }
        
        return result;
    }
    
    std::vector<int> getMediaByStatus(MediaStatus status) {
        std::lock_guard<std::mutex> lock(mediaMutex);
        std::vector<int> result;
        
        for (const auto& pair : media) {
            if (pair.second.status == status) {
                result.push_back(pair.first);
            }
        }
        
        return result;
    }
    
    bool changeMediaStatus(int inventoryNumber, MediaStatus newStatus) {
        return updateMedia(inventoryNumber, nullptr, nullptr, nullptr, nullptr,
                          nullptr, nullptr, nullptr, nullptr, &newStatus, nullptr);
    }
    
    std::vector<MediaGenre> getAvailableGenres() {
        return {
            MediaGenre::ACTION, MediaGenre::COMEDY, MediaGenre::DRAMA,
            MediaGenre::SCIFI, MediaGenre::HORROR, MediaGenre::DETECTIVE,
            MediaGenre::THRILLER, MediaGenre::MELODRAMA, MediaGenre::RPG,
            MediaGenre::STRATEGY, MediaGenre::SHOOTER, MediaGenre::RACING,
            MediaGenre::SIMULATOR
        };
    }
    
private:
    void loadMedia() {
        std::vector<std::string> lines = FileUtils::readLines(mediaFile);
        nextInventoryNumber = 1;
        
        for (const auto& line : lines) {
            if (!line.empty()) {
                Media m = Media::fromString(line);
                media[m.inventoryNumber] = m;
                nextInventoryNumber = std::max(nextInventoryNumber, m.inventoryNumber + 1);
            }
        }
    }
    
    void saveMedia() {
        std::vector<std::string> lines;
        for (const auto& pair : media) {
            lines.push_back(pair.second.toString());
        }
        FileUtils::writeLines(mediaFile, lines);
    }
    
    void initializeSampleData() {
        if (media.empty()) {
            // Добавляем несколько примеров носителей
            addMedia("Матрица", MediaType::DVD, MediaGenre::SCIFI, 1999, "Вачовски", 
                    AgeRating::SIXTEEN_PLUS, 100.0, 500.0, "Классика научной фантастики");
            addMedia("Кинг-Конг", MediaType::BLURAY, MediaGenre::ACTION, 2005, "Питер Джексон",
                    AgeRating::TWELVE_PLUS, 150.0, 800.0, "Ремейк классического фильма");
            addMedia("Grand Theft Auto V", MediaType::CONSOLE_PS4, MediaGenre::ACTION, 2013, "Rockstar Games",
                    AgeRating::EIGHTEEN_PLUS, 200.0, 2500.0, "Открытый мир, криминальная сага");
            addMedia("FIFA 23", MediaType::CONSOLE_PS5, MediaGenre::SIMULATOR, 2022, "EA Sports",
                    AgeRating::SIX_PLUS, 180.0, 3000.0, "Футбольный симулятор");
        }
    }
};

#endif // MEDIA_MANAGEMENT_H