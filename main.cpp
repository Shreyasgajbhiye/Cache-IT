#include "CacheServer.h"
#include <iostream>

int main() {
    const int DEFAULT_PORT = 6379; // The default Redis port

    try {
        CacheServer server(DEFAULT_PORT);
        server.start(); // This function blocks and runs the server
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal Server Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
