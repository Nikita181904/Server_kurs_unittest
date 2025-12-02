#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <cstdint>
#include <fstream>
#include "error_handler.h"

struct ServerConfig {
    std::string clientDbFile = "/etc/vcalc.conf";
    std::string logFile = "/var/log/vcalc.log";
    uint16_t port = 33333;
    
    bool validate() const {
        if (clientDbFile.empty()) {
            throw ConfigException("Client database file path cannot be empty");
        }
        
        if (logFile.empty()) {
            throw ConfigException("Log file path cannot be empty");
        }
        
        if (port < 1024) {
            throw ConfigException("Port must be in range 1024-65535");
        }
        
        // Проверка доступности файла базы данных
        std::ifstream testFile(clientDbFile);
        if (!testFile.is_open()) {
            throw FileException("Client database file not found: " + clientDbFile + 
                               ". Please create the file or check the path.");
        }
        testFile.close();
        
        return true;
    }
};

class Config {
private:
    ServerConfig config_;
    
public:
    bool parseCommandLine(int argc, char* argv[]);
    ServerConfig getConfig() const { return config_; }
    static void showHelp();
    
private:
    void setClientDbFile(const std::string& filename);
    void setLogFile(const std::string& filename);
    void setPort(const std::string& portStr);
};

#endif // CONFIG_H