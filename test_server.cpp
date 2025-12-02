#include <UnitTest++/UnitTest++.h>
#include "server.h"
#include <cmath>
#include <limits>

// Объявляем внешние функции для тестирования
extern bool checkMultiplicationOverflow(float a, float b);
extern float calculateProductWithOverflowCheck(const std::vector<float>& vector, Logger& logger);

SUITE(ServerTests) {
    TEST(CheckMultiplicationOverflowPositive) {
        float max_val = std::numeric_limits<float>::max();
        CHECK(checkMultiplicationOverflow(max_val, 2.0f));
        CHECK(!checkMultiplicationOverflow(max_val, 1.0f));
    }
    
    TEST(CheckMultiplicationOverflowNegative) {
        float min_val = std::numeric_limits<float>::lowest();
        CHECK(checkMultiplicationOverflow(min_val, 2.0f));
        CHECK(!checkMultiplicationOverflow(min_val, 1.0f));
    }
    
    TEST(CheckMultiplicationOverflowMixed) {
        float max_val = std::numeric_limits<float>::max();
        
        CHECK(checkMultiplicationOverflow(max_val, -2.0f));
        CHECK(checkMultiplicationOverflow(-2.0f, max_val));
    }
    
    TEST(CalculateProductNormal) {
        Logger logger("test_product.log");
        std::vector<float> vec = {2.0f, 3.0f, 4.0f};
        float result = calculateProductWithOverflowCheck(vec, logger);
        CHECK_CLOSE(24.0f, result, 0.001f);
        std::remove("test_product.log");
    }
    
    TEST(CalculateProductEmpty) {
        Logger logger("test_empty_vec.log");
        std::vector<float> vec;
        float result = calculateProductWithOverflowCheck(vec, logger);
        CHECK_CLOSE(0.0f, result, 0.001f);
        std::remove("test_empty_vec.log");
    }
    
    TEST(CalculateProductWithOverflow) {
        Logger logger("test_overflow.log");
        float max_val = std::numeric_limits<float>::max();
        std::vector<float> vec = {max_val, max_val};
        float result = calculateProductWithOverflowCheck(vec, logger);
        // Положительное переполнение → +inf
        CHECK(std::isinf(result) && result > 0);
        std::remove("test_overflow.log");
    }
    
    TEST(CalculateProductWithZero) {
        Logger logger("test_zero.log");
        std::vector<float> vec = {2.0f, 0.0f, 5.0f};
        float result = calculateProductWithOverflowCheck(vec, logger);
        CHECK_CLOSE(0.0f, result, 0.001f);
        std::remove("test_zero.log");
    }
    
    TEST(CalculateProductSingleElement) {
        Logger logger("test_single.log");
        std::vector<float> vec = {7.5f};
        float result = calculateProductWithOverflowCheck(vec, logger);
        CHECK_CLOSE(7.5f, result, 0.001f);
        std::remove("test_single.log");
    }
    
    TEST(CalculateProductPositiveOverflow) {
        Logger logger("test_pos_overflow.log");
        float max_val = std::numeric_limits<float>::max();
        std::vector<float> vec = {max_val, 2.0f};
        
        float result = calculateProductWithOverflowCheck(vec, logger);
        // Положительные числа → +inf
        CHECK(std::isinf(result) && result > 0);
        
        std::remove("test_pos_overflow.log");
    }
    
    TEST(CalculateProductNegativeOverflow) {
        Logger logger("test_neg_overflow.log");
        float max_val = std::numeric_limits<float>::max();
        std::vector<float> vec = {-max_val, 2.0f};
        
        float result = calculateProductWithOverflowCheck(vec, logger);
        // Разные знаки → -inf
        CHECK(std::isinf(result) && result < 0);
        
        std::remove("test_neg_overflow.log");
    }
    
    TEST(CalculateProductDoubleNegativeOverflow) {
        Logger logger("test_double_neg_overflow.log");
        float max_val = std::numeric_limits<float>::max();
        std::vector<float> vec = {-max_val, -max_val};
        
        float result = calculateProductWithOverflowCheck(vec, logger);
        // Два отрицательных → положительное произведение → +inf
        CHECK(std::isinf(result) && result > 0);
        
        std::remove("test_double_neg_overflow.log");
    }
    
    TEST(ServerConfigValidation) {
        ServerConfig config;
        config.clientDbFile = "test.conf";
        config.logFile = "test.log";
        config.port = 33333;
        
        // Создаем временный файл для теста
        std::ofstream file("test.conf");
        file << "user:pass\n";
        file.close();
        
        CHECK(config.validate());
        
        std::remove("test.conf");
    }
    
    TEST(ServerConfigInvalidPort) {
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
}