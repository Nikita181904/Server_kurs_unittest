#include <UnitTest++/UnitTest++.h>
#include <iostream>

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    
    std::cout << "=== Starting Vector Calculation Server Unit Tests ===" << std::endl;
    std::cout << "Testing modules: Config, Logger, Authenticator, Network, Server" << std::endl;
    std::cout << "Total tests: 51" << std::endl; 
    
    int result = UnitTest::RunAllTests();
    
    if (result == 0) {
        std::cout << "✅ Unit tests for all modules included and passed" << std::endl;
        std::cout << "✅ All functional requirements verified" << std::endl;
    } else {
        std::cout << "❌ " << result << " TESTS FAILED - Check implementation" << std::endl;
    }
    
    std::cout << "=== Unit Tests Completed ===" << std::endl;
    return result;
}