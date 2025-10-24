#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <memory>
#include "ThreadSafeCache.h"

/*
* CacheServer
*
* The "Boss" thread. This class is responsible for:
* 1. Initializing Winsock.
* 2. Creating and binding the main server socket.
* 3. Listening for new client connections.
* 4. When a new client connects, creating a ClientHandler
* object and spinning it off on a new std::thread.
*/
class CacheServer {
public:
    CacheServer(int port);
    ~CacheServer();

    // Starts the server and enters the main accept() loop
    void start();

private:
    // One-time Winsock initialization
    bool init_winsock();
    
    // Clean up Winsock
    void cleanup_winsock();

    int m_port;
    SOCKET m_serverSocket;
    std::shared_ptr<ThreadSafeCache> m_cache;
};
