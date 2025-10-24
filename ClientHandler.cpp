#include "ClientHandler.h"
#include <iostream>
#include <sstream>
#include <vector>

ClientHandler::ClientHandler(SOCKET clientSocket, std::shared_ptr<ThreadSafeCache> cache)
    : m_clientSocket(clientSocket), m_cache(cache) {}

ClientHandler::~ClientHandler() {
    // Shutdown and close the client socket
    shutdown(m_clientSocket, SD_SEND);
    closesocket(m_clientSocket);
}

void ClientHandler::handle() {
    char buffer[BUFFER_SIZE];
    int bytesReceived;

    try {
        // Main client loop
        while ((bytesReceived = recv(m_clientSocket, buffer, BUFFER_SIZE, 0)) > 0) {
            std::string command(buffer, bytesReceived);
            
            // Note: A real-world product would have a more complex
            // streaming protocol parser here. For this project, we assume
            // one recv() gets one full command (which telnet does).
            
            std::string response = parse_and_execute(command);
            
            // Send the response back to the client
            send(m_clientSocket, response.c_str(), (int)response.length(), 0);
        }

        if (bytesReceived == 0) {
            std::cout << "[ClientHandler] Client disconnected gracefully." << std::endl;
        } else {
            std::cerr << "[ClientHandler] recv failed with error: " << WSAGetLastError() << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "[ClientHandler] Exception: " << e.what() << std::endl;
    }
    
    // When the loop breaks (client disconnects), this thread
    // will end and this ClientHandler object will be destroyed,
    // automatically closing the socket in the destructor.
}

std::string ClientHandler::parse_and_execute(const std::string& raw_command) {
    std::stringstream ss(raw_command);
    std::string word;
    std::vector<std::string> tokens;
    
    // Split the command string by spaces
    while (ss >> word) {
        tokens.push_back(word);
    }

    if (tokens.empty()) {
        return "ERROR: No command received\n";
    }

    // Convert command to uppercase for case-insensitivity
    std::string command = tokens[0];
    for (char &c : command) { c = toupper(c); }


    // --- Command Processor ---

    if (command == "GET" && tokens.size() == 2) {
        auto value = m_cache->get(tokens[1]);
        if (value) {
            return "VALUE " + *value + "\n";
        } else {
            return "NIL\n";
        }
    }
    else if (command == "PUT" && tokens.size() == 3) {
        m_cache->put(tokens[1], tokens[2]);
        return "OK\n";
    }
    else if (command == "DEL" && tokens.size() == 2) {
        if (m_cache->del(tokens[1])) {
            return "DELETED\n";
        } else {
            return "NOT_FOUND\n";
        }
    }
    else {
        return "ERROR: Unknown command or wrong number of arguments\n";
    }
}
