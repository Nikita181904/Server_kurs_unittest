#include <UnitTest++/UnitTest++.h>
#include "authenticator.h"
#include "logger.h"
#include <fstream>

SUITE(AuthenticatorTests) {
    TEST(LoadValidUsersFile) {
        Logger logger("test_auth.log");
        Authenticator auth(logger);
        
        std::ofstream file("test_users.conf");
        file << "user1:password1\n";
        file << "user2:password2\n";
        file << "# Comment line\n";
        file << "user3:password3\n";
        file.close();
        
        CHECK(auth.loadUsers("test_users.conf"));
        CHECK(auth.userExists("user1"));
        CHECK(auth.userExists("user2"));
        CHECK(auth.userExists("user3"));
        
        std::remove("test_users.conf");
        std::remove("test_auth.log");
    }
    
    TEST(LoadFileWithCommentsAndEmptyLines) {
        Logger logger("test_auth2.log");
        Authenticator auth(logger);
        
        std::ofstream file("test_users2.conf");
        file << "# This is a comment\n";
        file << "\n";
        file << "user:password\n";
        file << "   \n";
        file << "# Another comment\n";
        file.close();
        
        CHECK(auth.loadUsers("test_users2.conf"));
        CHECK(auth.userExists("user"));
        
        std::remove("test_users2.conf");
        std::remove("test_auth2.log");
    }
    
    TEST(LoadNonExistentFile) {
        Logger logger("test_auth3.log");
        Authenticator auth(logger);
        
        CHECK_THROW(auth.loadUsers("nonexistent.conf"), FileException);
        std::remove("test_auth3.log");
    }
    
    TEST(LoadFileWithInvalidFormat) {
        Logger logger("test_auth4.log");
        Authenticator auth(logger);
        
        std::ofstream file("test_users4.conf");
        file << "invalid_line_without_colon\n";
        file << "user:password\n";
        file << "another_invalid\n";
        file.close();
        
        CHECK(auth.loadUsers("test_users4.conf"));
        CHECK(auth.userExists("user")); // Только валидная строка должна загрузиться
        CHECK(!auth.userExists("invalid_line_without_colon"));
        CHECK(!auth.userExists("another_invalid"));
        
        std::remove("test_users4.conf");
        std::remove("test_auth4.log");
    }
    
    TEST(GenerateSalt) {
        Logger logger("test_salt.log");
        Authenticator auth(logger);
        
        std::string salt = auth.generateSalt();
        CHECK_EQUAL(16, salt.length()); // 16 hex символов
        
        // Проверяем, что это hex строка
        for (char c : salt) {
            CHECK((isdigit(c) || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')));
        }
        
        std::remove("test_salt.log");
    }
    
    TEST(CalculateHash) {
        Logger logger("test_hash.log");
        Authenticator auth(logger);
        
        std::string salt = "0000000000000001";
        std::string password = "test";
        std::string hash = auth.calculateHash(salt, password);
        
        CHECK_EQUAL(40, hash.length()); 
        // Проверяем что хеш в верхнем регистре
        CHECK(hash.find_first_not_of("0123456789ABCDEF") == std::string::npos);
        
        std::remove("test_hash.log");
    }
    
    TEST(UserExists) {
        Logger logger("test_exists.log");
        Authenticator auth(logger);
        
        std::ofstream file("test_users5.conf");
        file << "existing_user:password\n";
        file.close();
        
        auth.loadUsers("test_users5.conf");
        CHECK(auth.userExists("existing_user"));
        CHECK(!auth.userExists("non_existing_user"));
        
        std::remove("test_users5.conf");
        std::remove("test_exists.log");
    }
    
    TEST(LoadEmptyFile) {
        Logger logger("test_empty.log");
        Authenticator auth(logger);
        
        std::ofstream file("empty.conf");
        file.close();
        
        CHECK_THROW(auth.loadUsers("empty.conf"), FileException);
        
        std::remove("empty.conf");
        std::remove("test_empty.log");
    }
    
    TEST(AuthenticatorConstructor) {
        Logger logger("test_constructor.log");
        Authenticator auth(logger);
        
        // Проверяем что объект создан
        // Изначально пользователей нет (только после загрузки из файла)
        CHECK(!auth.userExists("anyuser"));
        
        std::remove("test_constructor.log");
    }
}