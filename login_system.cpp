#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>

// Simple hashing function for demonstration
class PasswordHasher {
public:
    static std::string hashPassword(const std::string& password) {
        std::hash<std::string> hasher;
        size_t hash = hasher(password);
        std::stringstream ss;
        ss << std::hex << std::setfill('0') << std::setw(16) << hash;
        return ss.str();
    }
};

class UserManager {
private:
    std::string userDataFile;
    
public:
    UserManager() {
        userDataFile = "users.txt";
        
        // Check if users file exists, if not create it
        std::ifstream file(userDataFile);
        if (!file.is_open()) {
            std::ofstream newFile(userDataFile);
            newFile << "USERNAME:PASSWORD_HASH:CREATED_AT:LAST_LOGIN" << std::endl;
            newFile.close();
        } else {
            file.close();
        }
    }
    
    // Validate username
    bool isValidUsername(const std::string& username) {
        if (username.length() < 3 || username.length() > 20) {
            std::cout << "❌ Username must be between 3 and 20 characters." << std::endl;
            return false;
        }
        
        for (char c : username) {
            if (!isalnum(c) && c != '_') {
                std::cout << "❌ Username can only contain letters, numbers, and underscores." << std::endl;
                return false;
            }
        }
        return true;
    }
    
    // Validate password
    bool isValidPassword(const std::string& password) {
        if (password.length() < 6) {
            std::cout << "❌ Password must be at least 6 characters long." << std::endl;
            return false;
        }
        
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        std::string specialChars = "!@#$%^&*()-_=+[]{}|;:,.<>?";
        
        for (char c : password) {
            if (isupper(c)) hasUpper = true;
            if (islower(c)) hasLower = true;
            if (isdigit(c)) hasDigit = true;
            if (specialChars.find(c) != std::string::npos) hasSpecial = true;
        }
        
        if (!hasUpper || !hasLower || !hasDigit || !hasSpecial) {
            std::cout << "❌ Password must contain at least one uppercase, lowercase, digit, and special character." << std::endl;
            return false;
        }
        return true;
    }
    
    // Check if username exists
    bool usernameExists(const std::string& username) {
        std::ifstream file(userDataFile);
        std::string line;
        
        if (!file.is_open()) return false;
        
        // Skip header
        std::getline(file, line);
        
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string storedUsername;
            std::getline(ss, storedUsername, ':');
            
            if (storedUsername == username) {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }
    
    // Get current time as string
    std::string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        std::string timeStr(dt);
        timeStr.pop_back(); // Remove newline
        return timeStr;
    }
    
    // Registration function
    bool registerUser(const std::string& username, const std::string& password) {
        // Validate inputs
        if (!isValidUsername(username)) return false;
        if (!isValidPassword(password)) return false;
        
        // Check for duplicate
        if (usernameExists(username)) {
            std::cout << "❌ Username '" << username << "' already exists. Please choose a different username." << std::endl;
            return false;
        }
        
        // Hash password
        std::string hashedPassword = PasswordHasher::hashPassword(password);
        
        // Get current time
        std::string timestamp = getCurrentTime();
        
        // Store user credentials
        std::ofstream file(userDataFile, std::ios::app);
        if (!file.is_open()) {
            std::cout << "❌ Error opening user data file." << std::endl;
            return false;
        }
        
        file << username << ":" << hashedPassword << ":" << timestamp << ":Never" << std::endl;
        file.close();
        
        // Create user-specific file for additional data
        std::string userFilePath = username + "_profile.txt";
        std::ofstream userFile(userFilePath);
        if (userFile.is_open()) {
            userFile << "User created: " << timestamp << std::endl;
            userFile << "Email: (not set)" << std::endl;
            userFile << "Phone: (not set)" << std::endl;
            userFile << "Address: (not set)" << std::endl;
            userFile.close();
        }
        
        std::cout << "✅ Registration successful! Welcome, " << username << "!" << std::endl;
        return true;
    }
    
    // Login function
    bool loginUser(const std::string& username, const std::string& password) {
        if (username.empty() || password.empty()) {
            std::cout << "❌ Username and password cannot be empty." << std::endl;
            return false;
        }
        
        std::ifstream file(userDataFile);
        if (!file.is_open()) {
            std::cout << "❌ Error opening user data file." << std::endl;
            return false;
        }
        
        std::string line;
        // Skip header
        std::getline(file, line);
        
        std::string hashedPassword = PasswordHasher::hashPassword(password);
        
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string storedUsername, storedHashedPassword, createdAt, lastLogin;
            
            std::getline(ss, storedUsername, ':');
            std::getline(ss, storedHashedPassword, ':');
            std::getline(ss, createdAt, ':');
            std::getline(ss, lastLogin, ':');
            
            if (storedUsername == username) {
                if (storedHashedPassword == hashedPassword) {
                    // Update last login time
                    std::string currentTime = getCurrentTime();
                    
                    // Update the file with new last login
                    updateLastLogin(username, currentTime);
                    
                    std::cout << "✅ Login successful! Welcome back, " << username << "!" << std::endl;
                    std::cout << "📅 Last login: " << lastLogin << std::endl;
                    file.close();
                    return true;
                } else {
                    std::cout << "❌ Invalid password. Please try again." << std::endl;
                    file.close();
                    return false;
                }
            }
        }
        
        std::cout << "❌ Username '" << username << "' not found. Please register first." << std::endl;
        file.close();
        return false;
    }
    
    // Update last login time
    void updateLastLogin(const std::string& username, const std::string& newTime) {
        std::ifstream infile(userDataFile);
        std::vector<std::string> lines;
        std::string line;
        
        if (!infile.is_open()) return;
        
        // Read all lines
        while (std::getline(infile, line)) {
            lines.push_back(line);
        }
        infile.close();
        
        // Update the specific user's last login
        for (size_t i = 0; i < lines.size(); i++) {
            std::stringstream ss(lines[i]);
            std::string storedUsername, storedHashedPassword, createdAt, lastLogin;
            
            std::getline(ss, storedUsername, ':');
            std::getline(ss, storedHashedPassword, ':');
            std::getline(ss, createdAt, ':');
            std::getline(ss, lastLogin, ':');
            
            if (storedUsername == username) {
                lines[i] = storedUsername + ":" + storedHashedPassword + ":" + createdAt + ":" + newTime;
                break;
            }
        }
        
        // Write back to file
        std::ofstream outfile(userDataFile);
        if (outfile.is_open()) {
            for (const auto& l : lines) {
                outfile << l << std::endl;
            }
            outfile.close();
        }
    }
    
    // List all registered users
    void listAllUsers() {
        std::ifstream file(userDataFile);
        if (!file.is_open()) {
            std::cout << "❌ Error opening user data file." << std::endl;
            return;
        }
        
        std::string line;
        std::cout << "\n📋 Registered Users:\n";
        std::cout << "=" << std::string(50, '=') << "\n";
        
        // Skip header
        std::getline(file, line);
        
        int count = 0;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string username, hashedPassword, createdAt, lastLogin;
            
            std::getline(ss, username, ':');
            std::getline(ss, hashedPassword, ':');
            std::getline(ss, createdAt, ':');
            std::getline(ss, lastLogin, ':');
            
            std::cout << "👤 " << username << std::endl;
            std::cout << "   Created: " << createdAt << std::endl;
            std::cout << "   Last Login: " << lastLogin << std::endl;
            std::cout << "   " << std::string(40, '-') << std::endl;
            count++;
        }
        
        std::cout << "\nTotal users: " << count << "\n";
        file.close();
    }
};

// Main program with menu interface
int main() {
    UserManager userManager;
    int choice;
    std::string username, password;
    
    std::cout << "\n========================================\n";
    std::cout << "  🔐 LOGIN & REGISTRATION SYSTEM\n";
    std::cout << "========================================\n";
    
    while (true) {
        std::cout << "\n📌 MENU:\n";
        std::cout << "  1. Register\n";
        std::cout << "  2. Login\n";
        std::cout << "  3. View All Users (Admin)\n";
        std::cout << "  4. Exit\n";
        std::cout << "  Enter your choice: ";
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                std::cout << "\n📝 REGISTRATION:\n";
                std::cout << "  Enter username: ";
                std::getline(std::cin, username);
                std::cout << "  Enter password: ";
                std::getline(std::cin, password);
                
                userManager.registerUser(username, password);
                break;
                
            case 2:
                std::cout << "\n🔑 LOGIN:\n";
                std::cout << "  Enter username: ";
                std::getline(std::cin, username);
                std::cout << "  Enter password: ";
                std::getline(std::cin, password);
                
                userManager.loginUser(username, password);
                break;
                
            case 3:
                userManager.listAllUsers();
                break;
                
            case 4:
                std::cout << "\n👋 Goodbye! Thank you for using the system.\n";
                return 0;
                
            default:
                std::cout << "\n❌ Invalid choice. Please try again.\n";
                break;
        }
    }
    
    return 0;
}
