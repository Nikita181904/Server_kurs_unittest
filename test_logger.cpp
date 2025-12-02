#include <UnitTest++/UnitTest++.h>
#include "logger.h"
#include <fstream>
#include <sstream>

SUITE(LoggerTests) {
    TEST(CreateLoggerWithAutoDirectory) {
        Logger logger("test_logs/test.log");
        logger.info("Test message");
        
        std::ifstream file("test_logs/test.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        // Проверяем что в логе есть наше сообщение
        CHECK(content.find("Test message") != std::string::npos);
        
        file.close();
        
        std::remove("test_logs/test.log");
        std::remove("test_logs");
    }
    
    TEST(LogDifferentLevels) {
        Logger logger("test_levels.log");
        logger.info("Info message");
        logger.warning("Warning message"); 
        logger.error("Error message");
        logger.debug("Debug message");
        
        std::ifstream file("test_levels.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        CHECK(content.find("INFO") != std::string::npos);
        CHECK(content.find("WARNING") != std::string::npos);
        CHECK(content.find("ERROR") != std::string::npos);
        CHECK(content.find("DEBUG") != std::string::npos);
        
        file.close();
        
        std::remove("test_levels.log");
    }
    
    TEST(LogWithTimestamp) {
        Logger logger("test_timestamp.log");
        logger.info("Test message for timestamp");
        
        std::ifstream file("test_timestamp.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        // Проверяем что строка содержит уровень и сообщение
        CHECK(content.find("INFO") != std::string::npos);
        CHECK(content.find("Test message for timestamp") != std::string::npos);
        
        file.close();
        
        std::remove("test_timestamp.log");
    }
    
    TEST(LoggerToExistingFile) {
        // Сначала создаем файл
        std::ofstream testfile("existing.log");
        testfile << "Existing content\n";
        testfile.close();
        
        // Затем используем логгер
        Logger logger("existing.log");
        logger.info("New log entry");
        
        std::ifstream file("existing.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        CHECK(content.find("New log entry") != std::string::npos);
        file.close();
        
        std::remove("existing.log");
    }
    
    TEST(LoggerMultipleMessages) {
        Logger logger("multiple.log");
        logger.info("First message");
        logger.warning("Second message");
        logger.error("Third message");
        
        std::ifstream file("multiple.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        CHECK(content.find("First message") != std::string::npos);
        CHECK(content.find("Second message") != std::string::npos);
        CHECK(content.find("Third message") != std::string::npos);
        file.close();
        
        std::remove("multiple.log");
    }
    
    TEST(LoggerLevelsContent) {
        Logger logger("levels_content.log");
        logger.info("Information message");
        logger.warning("Warning message");
        logger.error("Error occurred");
        
        std::ifstream file("levels_content.log");
        CHECK(file.is_open());
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string content = buffer.str();
        
        // Проверяем конкретные строки
        CHECK(content.find("Information message") != std::string::npos);
        CHECK(content.find("Warning message") != std::string::npos);
        CHECK(content.find("Error occurred") != std::string::npos);
        
        file.close();
        
        std::remove("levels_content.log");
    }
}