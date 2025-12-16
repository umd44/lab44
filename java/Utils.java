package videorentalsystem;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.*;
import java.io.*;
import java.nio.file.*;

public class DateUtils {
    private static final DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
    private static final DateTimeFormatter dateOnlyFormatter = DateTimeFormatter.ofPattern("yyyy-MM-dd");
    
    public static String getCurrentDateTime() {
        return LocalDateTime.now().format(formatter);
    }
    
    public static String getCurrentDate() {
        return LocalDateTime.now().format(dateOnlyFormatter);
    }
    
    public static int calculateDaysDifference(String date1, String date2) {
        try {
            LocalDate d1 = LocalDate.parse(date1, dateOnlyFormatter);
            LocalDate d2 = LocalDate.parse(date2, dateOnlyFormatter);
            return (int) java.time.Duration.between(d1.atStartOfDay(), d2.atStartOfDay()).toDays();
        } catch (Exception e) {
            return 0;
        }
    }
}

class FileUtils {
    public static boolean fileExists(String filename) {
        return Files.exists(Paths.get(filename));
    }
    
    public static void ensureFileExists(String filename) throws IOException {
        Path path = Paths.get(filename);
        if (!Files.exists(path)) {
            Files.createDirectories(path.getParent());
            Files.createFile(path);
        }
    }
    
    public static List<String> readLines(String filename) throws IOException {
        return Files.readAllLines(Paths.get(filename));
    }
    
    public static void writeLines(String filename, List<String> lines) throws IOException {
        Files.write(Paths.get(filename), lines);
    }
    
    public static void appendLine(String filename, String line) throws IOException {
        Files.write(Paths.get(filename), (line + "\n").getBytes(), StandardOpenOption.CREATE, StandardOpenOption.APPEND);
    }
}

class ValidationUtils {
    public static boolean isValidPhone(String phone) {
        if (phone == null || phone.length() < 10 || phone.length() > 15) return false;
        for (char c : phone.toCharArray()) {
            if (!Character.isDigit(c) && c != '+' && c != '-' && c != '(' && c != ')') {
                return false;
            }
        }
        return true;
    }
    
    public static boolean isValidEmail(String email) {
        if (email == null) return true; // Email опционально
        int atPos = email.indexOf('@');
        int dotPos = email.lastIndexOf('.');
        return atPos != -1 && dotPos != -1 && dotPos > atPos + 1 && dotPos < email.length() - 1;
    }
    
    public static boolean isValidPassport(String passport) {
        if (passport == null || passport.length() != 10) return false;
        for (char c : passport.toCharArray()) {
            if (!Character.isDigit(c)) return false;
        }
        return true;
    }
}

class StringUtils {
    public static List<String> split(String str, char delimiter) {
        List<String> tokens = new ArrayList<>();
        if (str == null || str.isEmpty()) return tokens;
        
        StringTokenizer tokenizer = new StringTokenizer(str, String.valueOf(delimiter));
        while (tokenizer.hasMoreTokens()) {
            tokens.add(tokenizer.nextToken());
        }
        return tokens;
    }
    
    public static String trim(String str) {
        return str != null ? str.trim() : "";
    }
    
    public static String toLower(String str) {
        return str != null ? str.toLowerCase() : "";
    }
}