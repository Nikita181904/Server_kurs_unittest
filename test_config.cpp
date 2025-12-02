#include <UnitTest++/UnitTest++.h>
#include "config.h"
#include <fstream>
#include <cstdio>

SUITE(ConfigTests) {
    
    TEST(ShowHelpMethod) {
        Config::showHelp();
        CHECK(true);
    }
    
    TEST(ValidArguments) {
        std::ofstream testFile("test_users.conf");
        testFile << "user:password123\n";
        testFile.close();
        
        Config config;
        const char* argv[] = {"server", "-c", "test_users.conf", "-l", "test.log", "-p", "8080"};
        
        bool result = config.parseCommandLine(7, const_cast<char**>(argv));
        CHECK_EQUAL(true, result);
        
        if (result) {
            auto serverConfig = config.getConfig();
            CHECK_EQUAL("test_users.conf", serverConfig.clientDbFile);
            CHECK_EQUAL("test.log", serverConfig.logFile);
            CHECK_EQUAL(8080, serverConfig.port);
        }
        
        std::remove("test_users.conf");
        std::remove("test.log");
    }
    
    TEST(InvalidPortLow) {
        Config config;
        const char* argv[] = {"server", "-p", "80"};
        CHECK_THROW(config.parseCommandLine(3, const_cast<char**>(argv)), ConfigException);
    }
    
    TEST(InvalidPortHigh) {
        Config config;
        const char* argv[] = {"server", "-p", "70000"};
        CHECK_THROW(config.parseCommandLine(3, const_cast<char**>(argv)), ConfigException);
    }
    
    TEST(NonExistentDatabaseFile) {
        Config config;
        const char* argv[] = {"server", "-c", "nonexistent_file_12345.conf"};
        
        // Теперь должен бросать FileException
        CHECK_THROW(config.parseCommandLine(3, const_cast<char**>(argv)), FileException);
    }
    
	    TEST(NoArgumentsShowsHelp) {
	    Config config;
	    const char* argv[] = {"server"};
	    bool result = config.parseCommandLine(1, const_cast<char**>(argv));
	    CHECK_EQUAL(false, result);
	}
    
    TEST(HelpShortOption) {
        Config config;
        const char* argv[] = {"server", "-h"};
        bool result = config.parseCommandLine(2, const_cast<char**>(argv));
        CHECK_EQUAL(false, result);
    }
    
    TEST(HelpLongOption) {
        Config config;
        const char* argv[] = {"server", "--help"};
        bool result = config.parseCommandLine(2, const_cast<char**>(argv));
        CHECK_EQUAL(false, result);
    }
    
    TEST(ServerConfigDefaults) {
        ServerConfig config;
        CHECK_EQUAL("/etc/vcalc.conf", config.clientDbFile);
        CHECK_EQUAL("/var/log/vcalc.log", config.logFile);
        CHECK_EQUAL(33333, config.port);
    }
    
    TEST(ServerConfigValidationSuccess) {
        ServerConfig config;
        config.clientDbFile = "test.conf";
        config.logFile = "test.log";
        config.port = 8080;
        
        std::ofstream file("test.conf");
        file << "user:pass\n";
        file.close();
        
        CHECK(config.validate());
        std::remove("test.conf");
    }
    
    TEST(ServerConfigValidationEmptyDbFile) {
        ServerConfig config;
        config.clientDbFile = "";
        config.logFile = "test.log";
        config.port = 8080;
        CHECK_THROW(config.validate(), ConfigException);
    }
    
    TEST(ServerConfigValidationEmptyLogFile) {
        ServerConfig config;
        config.clientDbFile = "test.conf";
        config.logFile = "";
        config.port = 8080;
        
        std::ofstream file("test.conf");
        file << "user:pass\n";
        file.close();
        
        CHECK_THROW(config.validate(), ConfigException);
        std::remove("test.conf");
    }
    
    TEST(ServerConfigValidationInvalidPort) {
        ServerConfig config;
        config.clientDbFile = "test.conf";
        config.logFile = "test.log";
        config.port = 80; // < 1024
        
        std::ofstream file("test.conf");
        file << "user:pass\n";
        file.close();
        
        CHECK_THROW(config.validate(), ConfigException);
        std::remove("test.conf");
    }
    
    TEST(ServerConfigValidationNonExistentFile) {
        ServerConfig config;
        config.clientDbFile = "definitely_nonexistent_54321.conf";
        config.logFile = "test.log";
        config.port = 8080;
        
        // Прямой вызов validate должен бросать FileException
        CHECK_THROW(config.validate(), FileException);
    }
    
    TEST(ConfigObjectCreation) {
        Config config;
        CHECK(true);
    }
    
    TEST(ConfigGetConfig) {
        Config config;
        auto serverConfig = config.getConfig();
        CHECK_EQUAL("/etc/vcalc.conf", serverConfig.clientDbFile);
        CHECK_EQUAL("/var/log/vcalc.log", serverConfig.logFile);
        CHECK_EQUAL(33333, serverConfig.port);
    }
}