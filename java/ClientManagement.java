package videorentalsystem;

import java.util.*;

enum ClientStatus {
    ACTIVE, BLACKLISTED
}

class Client {
    public int clientId;
    public String firstName;
    public String lastName;
    public String middleName;
    public String birthDate;
    public String phone;
    public String email;
    public String passport;
    public String address;
    public double depositBalance;
    public int registrationDate;
    public ClientStatus status;
    public String blacklistReason;
    public int bonuses;
    
    public Client() {
        this.clientId = 0;
        this.depositBalance = 0.0;
        this.registrationDate = 0;
        this.status = ClientStatus.ACTIVE;
        this.bonuses = 0;
    }
    
    public Client(int id, String firstName, String lastName, String middleName,
                 String birthDate, String phone, String email,
                 String passport, String address) {
        this.clientId = id;
        this.firstName = firstName;
        this.lastName = lastName;
        this.middleName = middleName;
        this.birthDate = birthDate;
        this.phone = phone;
        this.email = email;
        this.passport = passport;
        this.address = address;
        this.depositBalance = 0.0;
        this.registrationDate = (int) (System.currentTimeMillis() / 1000);
        this.status = ClientStatus.ACTIVE;
        this.blacklistReason = "";
        this.bonuses = 0;
    }
    
    public String getFullName() {
        return lastName + " " + firstName + " " + middleName;
    }
    
    public String statusToString() {
        switch (status) {
            case ACTIVE: return "Активен";
            case BLACKLISTED: return "В черном списке";
            default: return "Неизвестно";
        }
    }
    
    public String toString() {
        return String.format("%d|%s|%s|%s|%s|%s|%s|%s|%s|%.2f|%d|%d|%s|%d",
                clientId, firstName, lastName, middleName, birthDate, phone, email,
                passport, address, depositBalance, registrationDate, status.ordinal(),
                blacklistReason, bonuses);
    }
    
    public static Client fromString(String str) {
        Client client = new Client();
        List<String> parts = StringUtils.split(str, '|');
        if (parts.size() >= 14) {
            client.clientId = Integer.parseInt(parts.get(0));
            client.firstName = parts.get(1);
            client.lastName = parts.get(2);
            client.middleName = parts.get(3);
            client.birthDate = parts.get(4);
            client.phone = parts.get(5);
            client.email = parts.get(6);
            client.passport = parts.get(7);
            client.address = parts.get(8);
            client.depositBalance = Double.parseDouble(parts.get(9));
            client.registrationDate = Integer.parseInt(parts.get(10));
            client.status = ClientStatus.values()[Integer.parseInt(parts.get(11))];
            client.blacklistReason = parts.get(12);
            client.bonuses = Integer.parseInt(parts.get(13));
        }
        return client;
    }
    
    public boolean canRent() {
        return status == ClientStatus.ACTIVE;
    }
    
    public void addToBlacklist(String reason) {
        this.status = ClientStatus.BLACKLISTED;
        this.blacklistReason = reason;
    }
    
    public void removeFromBlacklist() {
        this.status = ClientStatus.ACTIVE;
        this.blacklistReason = "";
    }
    
    public void addBonuses(int amount) {
        this.bonuses += amount;
    }
    
    public void useBonuses(int amount) {
        this.bonuses = Math.max(0, this.bonuses - amount);
    }
}

class ClientManager {
    private Map<Integer, Client> clients = new HashMap<>();
    private Map<String, Integer> phoneToClientId = new HashMap<>();
    private Map<String, Integer> passportToClientId = new HashMap<>();
    private String clientsFile;
    private int nextClientId = 1;
    
    public ClientManager(String clientsFile) throws IOException {
        this.clientsFile = clientsFile;
        FileUtils.ensureFileExists(clientsFile);
        loadClients();
    }
    
    public boolean addClient(String firstName, String lastName, String middleName,
                           String birthDate, String phone, String email,
                           String passport, String address) {
        // Проверяем уникальность телефона и паспорта
        if (phoneToClientId.containsKey(phone) || passportToClientId.containsKey(passport)) {
            return false;
        }
        
        Client newClient = new Client(nextClientId++, firstName, lastName, middleName, birthDate,
                                     phone, email, passport, address);
        
        clients.put(newClient.clientId, newClient);
        phoneToClientId.put(phone, newClient.clientId);
        passportToClientId.put(passport, newClient.clientId);
        
        saveClients();
        return true;
    }
    
    public boolean updateClient(int clientId, String firstName, String lastName, String middleName,
                              String birthDate, String phone, String email,
                              String passport, String address) {
        Client client = clients.get(clientId);
        if (client == null) {
            return false;
        }
        
        String oldPhone = client.phone;
        String oldPassport = client.passport;
        
        if (firstName != null) client.firstName = firstName;
        if (lastName != null) client.lastName = lastName;
        if (middleName != null) client.middleName = middleName;
        if (birthDate != null) client.birthDate = birthDate;
        if (phone != null) {
            // Проверяем уникальность нового телефона
            if (phoneToClientId.containsKey(phone) && !phone.equals(oldPhone)) {
                return false;
            }
            phoneToClientId.remove(oldPhone);
            phoneToClientId.put(phone, clientId);
            client.phone = phone;
        }
        if (email != null) client.email = email;
        if (passport != null) {
            // Проверяем уникальность нового паспорта
            if (passportToClientId.containsKey(passport) && !passport.equals(oldPassport)) {
                return false;
            }
            passportToClientId.remove(oldPassport);
            passportToClientId.put(passport, clientId);
            client.passport = passport;
        }
        if (address != null) client.address = address;
        
        saveClients();
        return true;
    }
    
    public Client findClientByPhone(String phone) {
        Integer clientId = phoneToClientId.get(phone);
        return clientId != null ? clients.get(clientId) : null;
    }
    
    public Client findClientByPassport(String passport) {
        Integer clientId = passportToClientId.get(passport);
        return clientId != null ? clients.get(clientId) : null;
    }
    
    public Client findClientById(int clientId) {
        return clients.get(clientId);
    }
    
    public List<Client> searchClients(String searchTerm) {
        List<Client> result = new ArrayList<>();
        
        String lowerSearchTerm = StringUtils.toLower(searchTerm != null ? searchTerm : "");
        
        for (Client client : clients.values()) {
            if (searchTerm == null || searchTerm.trim().isEmpty() ||
                StringUtils.toLower(client.getFullName()).contains(lowerSearchTerm) ||
                StringUtils.toLower(client.phone).contains(lowerSearchTerm) ||
                StringUtils.toLower(client.passport).contains(lowerSearchTerm)) {
                result.add(client);
            }
        }
        
        return result;
    }
    
    public boolean blockClient(int clientId, String reason) {
        Client client = clients.get(clientId);
        if (client == null) {
            return false;
        }
        
        client.addToBlacklist(reason);
        saveClients();
        return true;
    }
    
    public boolean unblockClient(int clientId) {
        Client client = clients.get(clientId);
        if (client == null) {
            return false;
        }
        
        client.removeFromBlacklist();
        saveClients();
        return true;
    }
    
    public boolean addDeposit(int clientId, double amount) {
        Client client = clients.get(clientId);
        if (client == null) {
            return false;
        }
        
        client.depositBalance += amount;
        saveClients();
        return true;
    }
    
    public boolean withdrawDeposit(int clientId, double amount) {
        Client client = clients.get(clientId);
        if (client == null || client.depositBalance < amount) {
            return false;
        }
        
        client.depositBalance -= amount;
        saveClients();
        return true;
    }
    
    public List<Client> getBlacklistedClients() {
        List<Client> result = new ArrayList<>();
        for (Client client : clients.values()) {
            if (client.status == ClientStatus.BLACKLISTED) {
                result.add(client);
            }
        }
        return result;
    }
    
    public List<Client> getAllClients() {
        return new ArrayList<>(clients.values());
    }
    
    public int getClientCount() {
        return clients.size();
    }
    
    private void loadClients() throws IOException {
        List<String> lines = FileUtils.readLines(clientsFile);
        nextClientId = 1;
        
        for (String line : lines) {
            if (!line.trim().isEmpty()) {
                Client client = Client.fromString(line);
                clients.put(client.clientId, client);
                phoneToClientId.put(client.phone, client.clientId);
                passportToClientId.put(client.passport, client.clientId);
                nextClientId = Math.max(nextClientId, client.clientId + 1);
            }
        }
    }
    
    private void saveClients() {
        try {
            List<String> lines = new ArrayList<>();
            for (Client client : clients.values()) {
                lines.add(client.toString());
            }
            FileUtils.writeLines(clientsFile, lines);
        } catch (IOException e) {
            System.err.println("Ошибка при сохранении клиентов: " + e.getMessage());
        }
    }
}