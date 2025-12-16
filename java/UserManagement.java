package videorentalsystem;

import java.util.*;

enum UserRole {
    OPERATOR, SENIOR_OPERATOR, ADMIN
}

class User {
    public int id;
    public String username;
    public String password;
    public String fullName;
    public UserRole role;
    public boolean isActive;
    public String createdDate;
    public String lastLoginDate;
    
    public User() {
        this.id = 0;
        this.role = UserRole.OPERATOR;
        this.isActive = true;
        this.createdDate = DateUtils.getCurrentDate();
        this.lastLoginDate = "";
    }
    
    public User(int id, String username, String password, String fullName, UserRole role) {
        this.id = id;
        this.username = username;
        this.password = password;
        this.fullName = fullName;
        this.role = role;
        this.isActive = true;
        this.createdDate = DateUtils.getCurrentDate();
        this.lastLoginDate = "";
    }
    
    public String roleToString() {
        switch (role) {
            case OPERATOR: return "Оператор";
            case SENIOR_OPERATOR: return "Старший оператор";
            case ADMIN: return "Администратор";
            default: return "Неизвестно";
        }
    }
    
    public String toString() {
        return String.format("%d|%s|%s|%s|%d|%b|%s|%s", 
                id, username, password, fullName, 
                role.ordinal(), isActive, createdDate, lastLoginDate);
    }
    
    public static User fromString(String str) {
        User user = new User();
        List<String> parts = StringUtils.split(str, '|');
        if (parts.size() >= 8) {
            user.id = Integer.parseInt(parts.get(0));
            user.username = parts.get(1);
            user.password = parts.get(2);
            user.fullName = parts.get(3);
            user.role = UserRole.values()[Integer.parseInt(parts.get(4))];
            user.isActive = Boolean.parseBoolean(parts.get(5));
            user.createdDate = parts.get(6);
            user.lastLoginDate = parts.get(7);
        }
        return user;
    }
}

class UserManager {
    private Map<Integer, User> users = new HashMap<>();
    private Map<String, Integer> usernameToId = new HashMap<>();
    private String usersFile;
    private int nextId = 1;
    
    public UserManager(String usersFile) throws IOException {
        this.usersFile = usersFile;
        FileUtils.ensureFileExists(usersFile);
        loadUsers();
        initializeDefaultUsers();
    }
    
    public boolean login(String username, String password, User loggedInUser) {
        Integer userId = usernameToId.get(username);
        if (userId != null) {
            User user = users.get(userId);
            if (user != null && user.isActive && user.password.equals(password)) {
                user.lastLoginDate = DateUtils.getCurrentDateTime();
                if (loggedInUser != null) {
                    loggedInUser.id = user.id;
                    loggedInUser.username = user.username;
                    loggedInUser.password = user.password;
                    loggedInUser.fullName = user.fullName;
                    loggedInUser.role = user.role;
                    loggedInUser.isActive = user.isActive;
                    loggedInUser.createdDate = user.createdDate;
                    loggedInUser.lastLoginDate = user.lastLoginDate;
                }
                saveUsers();
                return true;
            }
        }
        return false;
    }
    
    public boolean addUser(String username, String password, String fullName, UserRole role) {
        if (usernameToId.containsKey(username)) {
            return false;
        }
        
        User user = new User(nextId++, username, password, fullName, role);
        users.put(user.id, user);
        usernameToId.put(username, user.id);
        
        saveUsers();
        return true;
    }
    
    public boolean updateUser(int userId, String password, String fullName, UserRole role, Boolean isActive) {
        User user = users.get(userId);
        if (user == null) {
            return false;
        }
        
        if (password != null) user.password = password;
        if (fullName != null) user.fullName = fullName;
        if (role != null) user.role = role;
        if (isActive != null) user.isActive = isActive;
        
        saveUsers();
        return true;
    }
    
    public boolean deleteUser(int userId) {
        User user = users.remove(userId);
        if (user != null) {
            usernameToId.remove(user.username);
            saveUsers();
            return true;
        }
        return false;
    }
    
    public User getUserById(int userId) {
        return users.getOrDefault(userId, new User());
    }
    
    public List<User> getAllUsers() {
        return new ArrayList<>(users.values());
    }
    
    public boolean hasPermission(User user, UserRole requiredRole) {
        return user.role.ordinal() >= requiredRole.ordinal();
    }
    
    private void loadUsers() throws IOException {
        List<String> lines = FileUtils.readLines(usersFile);
        nextId = 1;
        
        for (String line : lines) {
            if (!line.trim().isEmpty()) {
                User user = User.fromString(line);
                users.put(user.id, user);
                usernameToId.put(user.username, user.id);
                nextId = Math.max(nextId, user.id + 1);
            }
        }
    }
    
    private void saveUsers() {
        try {
            List<String> lines = new ArrayList<>();
            for (User user : users.values()) {
                lines.add(user.toString());
            }
            FileUtils.writeLines(usersFile, lines);
        } catch (IOException e) {
            System.err.println("Ошибка при сохранении пользователей: " + e.getMessage());
        }
    }
    
    private void initializeDefaultUsers() {
        if (users.isEmpty()) {
            addUser("admin", "admin123", "Администратор системы", UserRole.ADMIN);
            addUser("senior", "senior123", "Старший оператор", UserRole.SENIOR_OPERATOR);
            addUser("operator", "operator123", "Оператор", UserRole.OPERATOR);
        }
    }
}