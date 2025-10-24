#include "CacheServer.h"
#include "ClientHandler.h"
#include <iostream>
#include <thread>

// Link the Winsock library
#pragma comment(lib, "ws2_32.lib")

CacheServer::CacheServer(int port)
    : m_port(port), m_serverSocket(INVALID_SOCKET) {
    m_cache = std::make_shared<ThreadSafeCache>();
}

CacheServer::~CacheServer() {
    if (m_serverSocket != INVALID_SOCKET) {
        closesocket(m_serverSocket);
    }
    cleanup_winsock();
}

bool CacheServer::init_winsock() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "[CacheServer] WSAStartup failed: " << result << std::endl;
        return false;
    }
    return true;
}

void CacheServer::cleanup_winsock() {
    WSACleanup();
}

void CacheServer::start() {
    if (!init_winsock()) {
        return;
    }

    // 1. Create the server socket
    m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_serverSocket == INVALID_SOCKET) {
        std::cerr << "[CacheServer] Socket creation failed: " << WSAGetLastError() << std::endl;
        cleanup_winsock();
        return;
    }

    // 2. Bind the socket to our address and port
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces
    serverAddr.sin_port = htons(m_port);

    if (bind(m_serverSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "[CacheServer] Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(m_serverSocket);
        cleanup_winsock();
        return;
    }

    // 3. Listen for connections
    if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "[CacheServer] Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(m_serverSocket);
        cleanup_winsock();
        return;
    }

    std::cout << "[CacheServer] CppCache server listening on port " << m_port << "..." << std::endl;

    // 4. The main server loop (Accepting clients)
    while (true) {
        SOCKET clientSocket = accept(m_serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "[CacheServer] Accept failed: " << WSAGetLastError() << std::endl;
            continue; // Keep trying
        }

        std::cout << "[CacheServer] Client connected!" << std::endl;

        // Create a ClientHandler for this new client.
        // We use std::make_shared so the object's lifetime is managed
        // automatically, even after the thread is detached.
        auto handler = std::make_shared<ClientHandler>(clientSocket, m_cache);

        // Create and detach the new thread.
        // The thread will run the ClientHandler::handle() method.
        // We detach it to "fire and forget" - the server can
        // immediately go back to accepting more clients.
        std::thread clientThread(&ClientHandler::handle, handler);
        clientThread.detach();
    }
}
