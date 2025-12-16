package videorentalsystem;

import java.util.*;

enum RentalStatus {
    ACTIVE, COMPLETED, OVERDUE
}

enum ReturnCondition {
    GOOD, MINOR_DAMAGE, MAJOR_DAMAGE, LOST
}

class RentedMedia {
    public int inventoryNumber;
    public double rentalRate;
    public double fullValue;
    public ReturnCondition condition;
    
    public RentedMedia() {
        this.inventoryNumber = 0;
        this.rentalRate = 0.0;
        this.fullValue = 0.0;
        this.condition = ReturnCondition.GOOD;
    }
    
    public RentedMedia(int invNum, double rate, double value) {
        this.inventoryNumber = invNum;
        this.rentalRate = rate;
        this.fullValue = value;
        this.condition = ReturnCondition.GOOD;
    }
}

class Rental {
    public int rentalId;
    public int clientId;
    public int issuedByUserId;
    public int returnedByUserId;
    public String issueDate;
    public String plannedReturnDate;
    public String actualReturnDate;
    public List<RentedMedia> rentedMedia = new ArrayList<>();
    public double depositAmount;
    public double rentalCost;
    public double overdueFine;
    public double damageCompensation;
    public RentalStatus status;
    public String notes;
    
    public Rental() {
        this.rentalId = 0;
        this.clientId = 0;
        this.issuedByUserId = 0;
        this.returnedByUserId = 0;
        this.depositAmount = 0.0;
        this.rentalCost = 0.0;
        this.overdueFine = 0.0;
        this.damageCompensation = 0.0;
        this.status = RentalStatus.ACTIVE;
        this.issueDate = DateUtils.getCurrentDateTime();
        this.plannedReturnDate = "";
        this.actualReturnDate = "";
    }
    
    public Rental(int id, int clientId, int userId, int rentalDays) {
        this.rentalId = id;
        this.clientId = clientId;
        this.issuedByUserId = userId;
        this.returnedByUserId = 0;
        this.depositAmount = 0.0;
        this.rentalCost = 0.0;
        this.overdueFine = 0.0;
        this.damageCompensation = 0.0;
        this.status = RentalStatus.ACTIVE;
        this.issueDate = DateUtils.getCurrentDateTime();
        this.plannedReturnDate = calculatePlannedReturnDate(rentalDays);
        this.actualReturnDate = "";
    }
    
    public String statusToString() {
        switch (status) {
            case ACTIVE: return "Активна";
            case COMPLETED: return "Завершена";
            case OVERDUE: return "Просрочена";
            default: return "Неизвестно";
        }
    }
    
    public String conditionToString(ReturnCondition condition) {
        switch (condition) {
            case GOOD: return "Без повреждений";
            case MINOR_DAMAGE: return "Незначительные повреждения";
            case MAJOR_DAMAGE: return "Критические повреждения";
            case LOST: return "Утерян";
            default: return "Неизвестно";
        }
    }
    
    public boolean isOverdue() {
        if (status != RentalStatus.ACTIVE) return false;
        String currentDate = DateUtils.getCurrentDate();
        return currentDate.compareTo(plannedReturnDate) > 0;
    }
    
    public int getDaysOverdue() {
        if (!isOverdue()) return 0;
        return DateUtils.calculateDaysDifference(plannedReturnDate, DateUtils.getCurrentDate());
    }
    
    public double calculateOverdueFine() {
        int daysOverdue = getDaysOverdue();
        if (daysOverdue <= 0) return 0.0;
        
        double maxFineRate = 0.0;
        for (RentedMedia media : rentedMedia) {
            maxFineRate = Math.max(maxFineRate, media.rentalRate);
        }
        
        return maxFineRate * 2.0 * daysOverdue; // Формула: (Тариф × 2) × Дни
    }
    
    public double getTotalReturnAmount() {
        return depositAmount - overdueFine - damageCompensation;
    }
    
    public void addMedia(RentedMedia media) {
        rentedMedia.add(media);
        depositAmount += media.fullValue;
        rentalCost += media.rentalRate; // Будет пересчитан с учетом дней
    }
    
    public void setRentalCost(double cost) {
        this.rentalCost = cost;
    }
    
    public void setReturnedByUser(int userId) {
        this.returnedByUserId = userId;
        this.actualReturnDate = DateUtils.getCurrentDateTime();
    }
    
    public void finalizeReturn(double fine, double compensation) {
        this.overdueFine = fine;
        this.damageCompensation = compensation;
        this.status = RentalStatus.COMPLETED;
    }
    
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append(rentalId).append("|").append(clientId).append("|")
          .append(issuedByUserId).append("|").append(returnedByUserId).append("|")
          .append(issueDate).append("|").append(plannedReturnDate).append("|")
          .append(actualReturnDate).append("|").append(depositAmount).append("|")
          .append(rentalCost).append("|").append(overdueFine).append("|")
          .append(damageCompensation).append("|").append(status.ordinal()).append("|")
          .append(notes).append("|");
        
        // Сохраняем информацию об арендованных носителях
        for (int i = 0; i < rentedMedia.size(); i++) {
            RentedMedia media = rentedMedia.get(i);
            sb.append(media.inventoryNumber).append(",")
              .append(media.rentalRate).append(",")
              .append(media.fullValue).append(",")
              .append(media.condition.ordinal());
            if (i < rentedMedia.size() - 1) sb.append(";");
        }
        
        return sb.toString();
    }
    
    public static Rental fromString(String str) {
        Rental rental = new Rental();
        List<String> parts = StringUtils.split(str, '|');
        if (parts.size() >= 14) {
            rental.rentalId = Integer.parseInt(parts.get(0));
            rental.clientId = Integer.parseInt(parts.get(1));
            rental.issuedByUserId = Integer.parseInt(parts.get(2));
            rental.returnedByUserId = Integer.parseInt(parts.get(3));
            rental.issueDate = parts.get(4);
            rental.plannedReturnDate = parts.get(5);
            rental.actualReturnDate = parts.get(6);
            rental.depositAmount = Double.parseDouble(parts.get(7));
            rental.rentalCost = Double.parseDouble(parts.get(8));
            rental.overdueFine = Double.parseDouble(parts.get(9));
            rental.damageCompensation = Double.parseDouble(parts.get(10));
            rental.status = RentalStatus.values()[Integer.parseInt(parts.get(11))];
            rental.notes = parts.get(12);
            
            // Парсим информацию об арендованных носителях
            if (parts.size() > 13 && !parts.get(13).trim().isEmpty()) {
                List<String> mediaParts = StringUtils.split(parts.get(13), ';');
                for (String mediaStr : mediaParts) {
                    List<String> mediaData = StringUtils.split(mediaStr, ',');
                    if (mediaData.size() >= 4) {
                        RentedMedia media = new RentedMedia();
                        media.inventoryNumber = Integer.parseInt(mediaData.get(0));
                        media.rentalRate = Double.parseDouble(mediaData.get(1));
                        media.fullValue = Double.parseDouble(mediaData.get(2));
                        media.condition = ReturnCondition.values()[Integer.parseInt(mediaData.get(3))];
                        rental.rentedMedia.add(media);
                    }
                }
            }
        }
        return rental;
    }
    
    private String calculatePlannedReturnDate(int days) {
        // Простая функция для добавления дней к текущей дате
        try {
            java.time.LocalDate today = java.time.LocalDate.now();
            java.time.LocalDate returnDate = today.plusDays(days);
            return returnDate.toString();
        } catch (Exception e) {
            return DateUtils.getCurrentDate();
        }
    }
}

class RentalManager {
    private Map<Integer, Rental> rentals = new HashMap<>();
    private Map<Integer, Set<Integer>> clientRentals = new HashMap<>(); // clientId -> rentalIds
    private Map<Integer, Integer> mediaRental = new HashMap<>(); // inventoryNumber -> rentalId
    private String rentalsFile;
    private int nextRentalId = 1;
    
    public RentalManager(String rentalsFile) throws IOException {
        this.rentalsFile = rentalsFile;
        FileUtils.ensureFileExists(rentalsFile);
        loadRentals();
    }
    
    public int createRental(int clientId, int userId, int rentalDays) {
        Rental newRental = new Rental(nextRentalId++, clientId, userId, rentalDays);
        rentals.put(newRental.rentalId, newRental);
        clientRentals.computeIfAbsent(clientId, k -> new HashSet<>()).add(newRental.rentalId);
        saveRentals();
        return newRental.rentalId;
    }
    
    public boolean addMediaToRental(int rentalId, int inventoryNumber, double rentalRate, double fullValue) {
        Rental rental = rentals.get(rentalId);
        if (rental == null) return false;
        
        // Проверяем, что носитель не арендован
        if (mediaRental.containsKey(inventoryNumber)) return false;
        
        RentedMedia media = new RentedMedia(inventoryNumber, rentalRate, fullValue);
        rental.addMedia(media);
        mediaRental.put(inventoryNumber, rentalId);
        
        saveRentals();
        return true;
    }
    
    public boolean finalizeRentalCost(int rentalId, double cost) {
        Rental rental = rentals.get(rentalId);
        if (rental == null) return false;
        
        rental.setRentalCost(cost);
        saveRentals();
        return true;
    }
    
    public Rental findRentalById(int rentalId) {
        return rentals.get(rentalId);
    }
    
    public Rental findRentalByMedia(int inventoryNumber) {
        Integer rentalId = mediaRental.get(inventoryNumber);
        return rentalId != null ? rentals.get(rentalId) : null;
    }
    
    public List<Rental> getClientRentals(int clientId) {
        List<Rental> result = new ArrayList<>();
        Set<Integer> rentalIds = clientRentals.get(clientId);
        if (rentalIds != null) {
            for (int rentalId : rentalIds) {
                Rental rental = rentals.get(rentalId);
                if (rental != null) {
                    result.add(rental);
                }
            }
        }
        return result;
    }
    
    public List<Rental> getActiveRentals() {
        List<Rental> result = new ArrayList<>();
        for (Rental rental : rentals.values()) {
            if (rental.status == RentalStatus.ACTIVE) {
                result.add(rental);
            }
        }
        return result;
    }
    
    public List<Rental> getOverdueRentals() {
        List<Rental> result = new ArrayList<>();
        for (Rental rental : rentals.values()) {
            if (rental.status == RentalStatus.ACTIVE && rental.isOverdue()) {
                result.add(rental);
            }
        }
        return result;
    }
    
    public boolean processReturn(int rentalId, int userId, Map<Integer, ReturnCondition> mediaConditions, double damageCompensation) {
        Rental rental = rentals.get(rentalId);
        if (rental == null) return false;
        
        // Устанавливаем состояние для каждого носителя
        for (RentedMedia media : rental.rentedMedia) {
            ReturnCondition condition = mediaConditions.get(media.inventoryNumber);
            if (condition != null) {
                media.condition = condition;
            }
        }
        
        // Вычисляем штраф за просрочку
        double overdueFine = rental.calculateOverdueFine();
        
        // Завершаем аренду
        rental.finalizeReturn(overdueFine, damageCompensation);
        rental.setReturnedByUser(userId);
        
        // Освобождаем носители
        for (RentedMedia media : rental.rentedMedia) {
            mediaRental.remove(media.inventoryNumber);
        }
        
        saveRentals();
        return true;
    }
    
    public void updateOverdueStatuses() {
        for (Rental rental : rentals.values()) {
            if (rental.status == RentalStatus.ACTIVE && rental.isOverdue()) {
                rental.status = RentalStatus.OVERDUE;
            }
        }
        saveRentals();
    }
    
    public List<Rental> getRentalsByDateRange(String startDate, String endDate) {
        List<Rental> result = new ArrayList<>();
        
        for (Rental rental : rentals.values()) {
            if (rental.issueDate.compareTo(startDate) >= 0 && 
                rental.issueDate.compareTo(endDate + " 23:59:59") <= 0) {
                result.add(rental);
            }
        }
        
        return result;
    }
    
    public int getTotalActiveRentals() {
        return getActiveRentals().size();
    }
    
    public int getTotalOverdueRentals() {
        return getOverdueRentals().size();
    }
    
    public double getTotalRevenue() {
        double total = 0.0;
        for (Rental rental : rentals.values()) {
            if (rental.status == RentalStatus.COMPLETED) {
                total += rental.rentalCost + rental.overdueFine;
            }
        }
        return total;
    }
    
    private void loadRentals() throws IOException {
        List<String> lines = FileUtils.readLines(rentalsFile);
        nextRentalId = 1;
        
        for (String line : lines) {
            if (!line.trim().isEmpty()) {
                Rental rental = Rental.fromString(line);
                rentals.put(rental.rentalId, rental);
                clientRentals.computeIfAbsent(rental.clientId, k -> new HashSet<>()).add(rental.rentalId);
                
                // Обновляем карту арендованных носителей
                for (RentedMedia media : rental.rentedMedia) {
                    if (rental.status == RentalStatus.ACTIVE) {
                        mediaRental.put(media.inventoryNumber, rental.rentalId);
                    }
                }
                
                nextRentalId = Math.max(nextRentalId, rental.rentalId + 1);
            }
        }
    }
    
    private void saveRentals() {
        try {
            List<String> lines = new ArrayList<>();
            for (Rental rental : rentals.values()) {
                lines.add(rental.toString());
            }
            FileUtils.writeLines(rentalsFile, lines);
        } catch (IOException e) {
            System.err.println("Ошибка при сохранении аренд: " + e.getMessage());
        }
    }
}