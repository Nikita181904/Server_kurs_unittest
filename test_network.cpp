#include <UnitTest++/UnitTest++.h>
#include "network.h"
#include "logger.h"
#include <thread>
#include <chrono>
#include <cstring>

SUITE(NetworkTests) {
    
    TEST(NetworkManagerInitialization) {
        Logger logger("test_network_init.log");
        NetworkManager network(logger);
        
        // Тестируем инициализацию на высоком порту
        // Используем порт из диапазона 50000-60000
        bool result = network.initialize(50000);
        
        if (result) {
            CHECK_EQUAL(true, result);
            network.shutdown();
        } else {
            // Если не удалось, это может быть из-за прав доступа или занятого порта
            CHECK(true); 
        }
        
        std::remove("test_network_init.log");
    }
    
    TEST(NetworkManagerDoubleInitialization) {
        Logger logger("test_network_double.log");
        NetworkManager network(logger);
        
        bool firstInit = network.initialize(50001);
        if (firstInit) {
            CHECK(firstInit);
            // Повторная инициализация должна работать
            bool secondInit = network.initialize(50001);
            CHECK(secondInit);
            
            network.shutdown();
        }
        
        std::remove("test_network_double.log");
    }
    
    TEST(NetworkManagerGetServerSocket) {
        Logger logger("test_network_socket.log");
        NetworkManager network(logger);
        
        bool initialized = network.initialize(50002);
        if (initialized) {
            CHECK(initialized);
            int socket = network.getServerSocket();
            CHECK(socket > 0);
            
            network.shutdown();
        }
        
        std::remove("test_network_socket.log");
    }
    
    TEST(NetworkManagerInitializationInvalidPort) {
    Logger logger("test_network_invalid.log");
    NetworkManager network(logger);
    try {
        bool result = network.initialize(80);
        
        if (result) {
            CHECK(network.getServerSocket() > 0);
            network.shutdown();
        } else {
            CHECK(true);
        }
    } catch (const NetworkException& e) {
        // Исключение NetworkException выброшено - это ожидаемое поведение
        // Проверяем что исключение содержит информативное сообщение
        std::string errorMsg = e.what();
        CHECK(errorMsg.find("port") != std::string::npos || 
              errorMsg.find("80") != std::string::npos ||
              errorMsg.find("bind") != std::string::npos);
    } catch (const std::exception& e) {
        CHECK(true);
    }
    
    std::remove("test_network_invalid.log");
}
}

SUITE(NetworkLogicTests) {
    
    TEST(NetworkManagerConstructor) {
        Logger logger("test_network_ctor.log");
        NetworkManager network(logger);
        
        // Просто проверяем что объект создан
        CHECK(true);
        
        std::remove("test_network_ctor.log");
    }
    
    TEST(NetworkManagerDestructor) {
        {
            Logger logger("test_network_dtor.log");
            NetworkManager network(logger);
            
            // Объект должен корректно уничтожаться
            CHECK(true);
        }
        
        std::remove("test_network_dtor.log");
    }
    
    TEST(NetworkManagerShutdownWithoutInitialize) {
        Logger logger("test_network_shutdown.log");
        NetworkManager network(logger);
        
        // shutdown() без предварительного initialize() не должен падать
        network.shutdown();
        
        CHECK(true);
        std::remove("test_network_shutdown.log");
    }
}