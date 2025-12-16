package videorentalsystem;

import java.util.*;

enum MediaType {
    DVD, BLURAY, CONSOLE_PS4, CONSOLE_PS5, CONSOLE_XBOX_SERIES
}

enum MediaGenre {
    ACTION, COMEDY, DRAMA, SCIFI, HORROR, DETECTIVE, THRILLER, MELODRAMA,
    RPG, STRATEGY, SHOOTER, RACING, SIMULATOR
}

enum AgeRating {
    ZERO_PLUS, SIX_PLUS, TWELVE_PLUS, SIXTEEN_PLUS, EIGHTEEN_PLUS
}

enum MediaStatus {
    AVAILABLE, RENTED, UNDER_RESTAURATION, DISPOSED
}

class Media {
    public int inventoryNumber;
    public String title;
    public MediaType type;
    public MediaGenre genre;
    public int releaseYear;
    public String director;
    public AgeRating ageRating;
    public double rentalRate;
    public double fullValue;
    public MediaStatus status;
    public String description;
    public String addedDate;
    
    public Media() {
        this.inventoryNumber = 0;
        this.type = MediaType.DVD;
        this.genre = MediaGenre.ACTION;
        this.releaseYear = 2000;
        this.ageRating = AgeRating.ZERO_PLUS;
        this.rentalRate = 0.0;
        this.fullValue = 0.0;
        this.status = MediaStatus.AVAILABLE;
    }
    
    public Media(int invNumber, String title, MediaType type, MediaGenre genre,
                int year, String director, AgeRating rating, 
                double rental, double fullCost) {
        this.inventoryNumber = invNumber;
        this.title = title;
        this.type = type;
        this.genre = genre;
        this.releaseYear = year;
        this.director = director;
        this.ageRating = rating;
        this.rentalRate = rental;
        this.fullValue = fullCost;
        this.status = MediaStatus.AVAILABLE;
        this.description = "";
        this.addedDate = DateUtils.getCurrentDate();
    }
    
    public String typeToString() {
        switch (type) {
            case DVD: return "DVD";
            case BLURAY: return "Blu-ray";
            case CONSOLE_PS4: return "PS4";
            case CONSOLE_PS5: return "PS5";
            case CONSOLE_XBOX_SERIES: return "Xbox";
            default: return "Неизвестно";
        }
    }
    
    public String genreToString() {
        switch (genre) {
            case ACTION: return "Боевик";
            case COMEDY: return "Комедия";
            case DRAMA: return "Драма";
            case SCIFI: return "Фантастика";
            case HORROR: return "Ужасы";
            case DETECTIVE: return "Детектив";
            case THRILLER: return "Триллер";
            case MELODRAMA: return "Мелодрама";
            case RPG: return "RPG";
            case STRATEGY: return "Стратегия";
            case SHOOTER: return "Шутер";
            case RACING: return "Гонки";
            case SIMULATOR: return "Симулятор";
            default: return "Неизвестно";
        }
    }
    
    public String ageRatingToString() {
        switch (ageRating) {
            case ZERO_PLUS: return "0+";
            case SIX_PLUS: return "6+";
            case TWELVE_PLUS: return "12+";
            case SIXTEEN_PLUS: return "16+";
            case EIGHTEEN_PLUS: return "18+";
            default: return "Неизвестно";
        }
    }
    
    public String statusToString() {
        switch (status) {
            case AVAILABLE: return "Доступен";
            case RENTED: return "Арендован";
            case UNDER_RESTAURATION: return "На реставрации";
            case DISPOSED: return "Списан";
            default: return "Неизвестно";
        }
    }
    
    public String toString() {
        return String.format("%d|%s|%d|%d|%d|%s|%d|%.2f|%.2f|%d|%s|%s",
                inventoryNumber, title, type.ordinal(), genre.ordinal(),
                releaseYear, director, ageRating.ordinal(), rentalRate, fullValue,
                status.ordinal(), description, addedDate);
    }
    
    public static Media fromString(String str) {
        Media media = new Media();
        List<String> parts = StringUtils.split(str, '|');
        if (parts.size() >= 12) {
            media.inventoryNumber = Integer.parseInt(parts.get(0));
            media.title = parts.get(1);
            media.type = MediaType.values()[Integer.parseInt(parts.get(2))];
            media.genre = MediaGenre.values()[Integer.parseInt(parts.get(3))];
            media.releaseYear = Integer.parseInt(parts.get(4));
            media.director = parts.get(5);
            media.ageRating = AgeRating.values()[Integer.parseInt(parts.get(6))];
            media.rentalRate = Double.parseDouble(parts.get(7));
            media.fullValue = Double.parseDouble(parts.get(8));
            media.status = MediaStatus.values()[Integer.parseInt(parts.get(9))];
            media.description = parts.get(10);
            media.addedDate = parts.get(11);
        }
        return media;
    }
    
    public boolean isAvailableForRental() {
        return status == MediaStatus.AVAILABLE;
    }
    
    public void setStatus(MediaStatus newStatus) {
        this.status = newStatus;
    }
}

class MediaManager {
    private Map<Integer, Media> media = new HashMap<>();
    private String mediaFile;
    private int nextInventoryNumber = 1;
    
    public MediaManager(String mediaFile) throws IOException {
        this.mediaFile = mediaFile;
        FileUtils.ensureFileExists(mediaFile);
        loadMedia();
        initializeSampleData();
    }
    
    public boolean addMedia(String title, MediaType type, MediaGenre genre,
                           int year, String director, AgeRating rating,
                           double rental, double fullCost, String description) {
        Media newMedia = new Media(nextInventoryNumber++, title, type, genre, year, director,
                                  rating, rental, fullCost);
        newMedia.description = description;
        
        media.put(newMedia.inventoryNumber, newMedia);
        saveMedia();
        return true;
    }
    
    public boolean updateMedia(int inventoryNumber, String title, MediaType type, MediaGenre genre,
                              Integer year, String director, AgeRating rating,
                              Double rental, Double fullCost, MediaStatus status, String description) {
        Media m = media.get(inventoryNumber);
        if (m == null) {
            return false;
        }
        
        if (title != null) m.title = title;
        if (type != null) m.type = type;
        if (genre != null) m.genre = genre;
        if (year != null) m.releaseYear = year;
        if (director != null) m.director = director;
        if (rating != null) m.ageRating = rating;
        if (rental != null) m.rentalRate = rental;
        if (fullCost != null) m.fullValue = fullCost;
        if (status != null) m.status = status;
        if (description != null) m.description = description;
        
        saveMedia();
        return true;
    }
    
    public boolean deleteMedia(int inventoryNumber) {
        Media removed = media.remove(inventoryNumber);
        if (removed != null) {
            saveMedia();
            return true;
        }
        return false;
    }
    
    public Media getMediaByInventoryNumber(int inventoryNumber) {
        return media.getOrDefault(inventoryNumber, new Media());
    }
    
    public List<Media> searchMedia(String title, MediaType type, MediaGenre genre,
                                  Integer yearFrom, Integer yearTo, AgeRating rating, MediaStatus status) {
        List<Media> result = new ArrayList<>();
        
        for (Media m : media.values()) {
            // Фильтрация по названию (частичное совпадение)
            if (title != null && !title.trim().isEmpty() && 
                !StringUtils.toLower(m.title).contains(StringUtils.toLower(title))) {
                continue;
            }
            
            if (type != null && m.type != type) continue;
            if (genre != null && m.genre != genre) continue;
            if (yearFrom != null && m.releaseYear < yearFrom) continue;
            if (yearTo != null && m.releaseYear > yearTo) continue;
            if (rating != null && m.ageRating != rating) continue;
            if (status != null && m.status != status) continue;
            
            result.add(m);
        }
        
        return result;
    }
    
    public List<Media> getAvailableMedia() {
        List<Media> result = new ArrayList<>();
        for (Media m : media.values()) {
            if (m.isAvailableForRental()) {
                result.add(m);
            }
        }
        return result;
    }
    
    public List<Media> getAllMedia() {
        return new ArrayList<>(media.values());
    }
    
    public List<Integer> getMediaByStatus(MediaStatus status) {
        List<Integer> result = new ArrayList<>();
        for (Media m : media.values()) {
            if (m.status == status) {
                result.add(m.inventoryNumber);
            }
        }
        return result;
    }
    
    public boolean changeMediaStatus(int inventoryNumber, MediaStatus newStatus) {
        return updateMedia(inventoryNumber, null, null, null, null, null, null, null, null, newStatus, null);
    }
    
    public MediaGenre[] getAvailableGenres() {
        return MediaGenre.values();
    }
    
    private void loadMedia() throws IOException {
        List<String> lines = FileUtils.readLines(mediaFile);
        nextInventoryNumber = 1;
        
        for (String line : lines) {
            if (!line.trim().isEmpty()) {
                Media m = Media.fromString(line);
                media.put(m.inventoryNumber, m);
                nextInventoryNumber = Math.max(nextInventoryNumber, m.inventoryNumber + 1);
            }
        }
    }
    
    private void saveMedia() {
        try {
            List<String> lines = new ArrayList<>();
            for (Media m : media.values()) {
                lines.add(m.toString());
            }
            FileUtils.writeLines(mediaFile, lines);
        } catch (IOException e) {
            System.err.println("Ошибка при сохранении носителей: " + e.getMessage());
        }
    }
    
    private void initializeSampleData() {
        if (media.isEmpty()) {
            try {
                addMedia("Матрица", MediaType.DVD, MediaGenre.SCIFI, 1999, "Вачовски", 
                        AgeRating.SIXTEEN_PLUS, 100.0, 500.0, "Классика научной фантастики");
                addMedia("Кинг-Конг", MediaType.BLURAY, MediaGenre.ACTION, 2005, "Питер Джексон",
                        AgeRating.TWELVE_PLUS, 150.0, 800.0, "Ремейк классического фильма");
                addMedia("Grand Theft Auto V", MediaType.CONSOLE_PS4, MediaGenre.ACTION, 2013, "Rockstar Games",
                        AgeRating.EIGHTEEN_PLUS, 200.0, 2500.0, "Открытый мир, криминальная сага");
                addMedia("FIFA 23", MediaType.CONSOLE_PS5, MediaGenre.SIMULATOR, 2022, "EA Sports",
                        AgeRating.SIX_PLUS, 180.0, 3000.0, "Футбольный симулятор");
            } catch (Exception e) {
                System.err.println("Ошибка при инициализации данных: " + e.getMessage());
            }
        }
    }
}