#include "config.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <cstdlib>
#include <unistd.h>
#include <getopt.h>

bool Config::parseCommandLine(int argc, char* argv[]) {
    if (argc == 1) {
        showHelp();
        return false;
    }
    
    // Определение длинных опций
    static struct option long_options[] = {
        {"help",   no_argument,       nullptr, 'h'},
        {"config", required_argument, nullptr, 'c'},
        {"log",    required_argument, nullptr, 'l'},
        {"port",   required_argument, nullptr, 'p'},
        {nullptr,  0,                 nullptr, 0}
    };
    
    optind = 1;
    
    int opt;
    int option_index = 0;
    
    while ((opt = getopt_long(argc, argv, "hc:l:p:", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'h':
                showHelp();
                return false;
                
            case 'c':
                setClientDbFile(optarg);
                break;
                
            case 'l':
                setLogFile(optarg);
                break;
                
            case 'p':
                setPort(optarg);
                break;
                
            case '?':
                throw ConfigException("Invalid command line options");
                
            default:
                throw ConfigException("Error parsing command line options");
        }
    }
    
    // Проверка на лишние аргументы
    if (optind < argc) {
        std::string extra_args;
        for (int i = optind; i < argc; i++) {
            if (!extra_args.empty()) extra_args += " ";
            extra_args += argv[i];
        }
        throw ConfigException("Unexpected arguments: " + extra_args);
    }
    
    return config_.validate();
}

void Config::setClientDbFile(const std::string& filename) {
    config_.clientDbFile = filename;
}

void Config::setLogFile(const std::string& filename) {
    config_.logFile = filename;
}

void Config::setPort(const std::string& portStr) {
    try {
        long port_long = std::stol(portStr);
        if (port_long < 1024 || port_long > 65535) {
            throw ConfigException("Port must be in range 1024-65535");
        }
        config_.port = static_cast<uint16_t>(port_long);
    } catch (const std::invalid_argument&) {
        throw ConfigException("Invalid port number: " + portStr);
    } catch (const std::out_of_range&) {
        throw ConfigException("Port number out of range: " + portStr);
    }
}

void Config::showHelp() {
    std::cout << "Server for vector calculations\n"
              << "Technical requirements:\n"
              << "  - Default port: 33333\n"
              << "  - Default client database: /etc/vcalc.conf\n"
              << "  - Default log file: /var/log/vcalc.log\n"
              << "  - Client sends: vectors with float values\n"
              << "  - Single-threaded request processing\n"
              << "  - SHA-1 authentication with server-side salt\n"
              << "  - Binary data protocol\n\n"
              << "Usage: server [OPTIONS]\n\n"
              << "Options:\n"
              << "  -h, --help          Show this help message\n"
              << "  -c, --config FILE   Client database file (default: /etc/vcalc.conf)\n"
              << "  -l, --log FILE      Log file (default: /var/log/vcalc.log)\n"
              << "  -p, --port PORT     Server port (default: 33333, range: 1024-65535)\n\n"
              << "Client database format:\n"
              << "  Each line: username:password\n"
              << "  Example: user:P@ssW0rd\n\n"
              << "Examples:\n"
              << "  server -c /etc/my_vcalc.conf -l /var/log/my_vcalc.log -p 8080\n"
              << "  server --config /etc/vcalc.conf --port 44444\n"
              << "  server -p 12345  # Use custom port with other default settings\n";
}