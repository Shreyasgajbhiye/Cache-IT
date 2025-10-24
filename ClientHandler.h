#pragma once

// Note: <winsock2.h> MUST be included before <windows.h>
// We only need the SOCKET type, which is defined in winsock2.h
#include <winsock2.h>
#include <string>
#include <memory>
#include "ThreadSafeCache.h"

/*
* ClientHandler
*
* This class is responsible for all communication with a single client.
* Each instance will be run on its own dedicated thread.
*/
class ClientHandler {
public:
    // Constructor: Takes the client's socket and a shared pointer to the *one* cache
    ClientHandler(SOCKET clientSocket, std::shared_ptr<ThreadSafeCache> cache);
    
    // Destructor: Cleans up the socket
    ~ClientHandler();

    // The main function for the client thread.
    // This will loop, reading commands and sending responses.
    void handle();

private:
    // Helper function to parse a raw command string and execute it
    std::string parse_and_execute(const std::string& command);

    SOCKET m_clientSocket;
    std::shared_ptr<ThreadSafeCache> m_cache;
    static const int BUFFER_SIZE = 1024;
};
