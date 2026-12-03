
/**
 * @file main.cpp
 * @brief ESP32 Wi-Fi Audio Control System.
 *
 * @details
 * ESP32 operates as a Wi-Fi Access Point and HTTP server.
 *
 * Endpoints:
 * "/"       - Server status
 * "/status" - System status and last command
 * "/control" - Media command processing
 *
 * Supported commands:
 * Play, Pause, Next, Previous
 *
 * Concepts demonstrated:
 * 1. Classes and Objects
 * 2. Encapsulation
 * 3. Queue (FIFO)
 *
 * @version 3.0
 * @date December 2026
 */

#include <WiFi.h>
#include <WebServer.h>

// ==================================================
// 1. WI-FI CONFIGURATION
// ==================================================

const char* ssid = "ESP32_Audio_Analyser";
const char* password = "ESP32audio123";

// ==================================================
// 2. HTTP SERVER
// ==================================================

WebServer server(80);

// ==================================================
// 3. MEDIA CONTROLLER CLASS (OOP)
// ==================================================

class MediaController {

private:

    String lastCommand = "NONE";

public:

    // Validate media commands
    bool isValidCommand(String action) {

        return (
            action == "play" ||
            action == "pause" ||
            action == "next" ||
            action == "previous"
        );
    }

    // Store accepted command
    void setCommand(String action) {

        lastCommand = action;
    }

    // Return latest command
    String getLastCommand() {

        return lastCommand;
    }
};

// Create MediaController object
MediaController media;

// ==================================================
// 4. COMMAND QUEUE CLASS (FIFO DATA STRUCTURE)
// ==================================================

class CommandQueue {

private:

    static const int MAX_SIZE = 10;

    String commands[MAX_SIZE];

    int front = 0;
    int rear = -1;
    int count = 0;

public:

    // Add command to queue
    bool enqueue(String command) {

        if (isFull()) {
            return false;
        }

        rear = (rear + 1) % MAX_SIZE;

        commands[rear] = command;

        count++;

        return true;
    }

    // Remove oldest command
    bool dequeue(String &command) {

        if (isEmpty()) {
            return false;
        }

        command = commands[front];

        front = (front + 1) % MAX_SIZE;

        count--;

        return true;
    }

    // Check whether queue is empty
    bool isEmpty() {

        return count == 0;
    }

    // Check whether queue is full
    bool isFull() {

        return count == MAX_SIZE;
    }

    // Return number of queued commands
    int size() {

        return count;
    }
};

// Create CommandQueue object
CommandQueue commandQueue;

// ==================================================
// 5. ROOT ENDPOINT
// ==================================================

void handleRoot() {

    server.send(
        200,
        "text/plain",
        "ESP32 Spotify Controller RUNNING"
    );
}

// ==================================================
// 6. STATUS ENDPOINT
// ==================================================

void handleStatus() {

    String json =
        "{\"status\":\"RUNNING\",\"last_command\":\""
        + media.getLastCommand() + "\"}";

    server.send(
        200,
        "application/json",
        json
    );
}

// ==================================================
// 7. CONTROL ENDPOINT
// ==================================================

void handleControl() {

    // Check action parameter
    if (!server.hasArg("action")) {

        server.send(
            400,
            "text/plain",
            "Missing action"
        );

        return;
    }

    // Read requested command
    String action = server.arg("action");

    action.toLowerCase();

    // Validate command
    if (!media.isValidCommand(action)) {

        server.send(
            400,
            "application/json",
            "{\"success\":false,\"message\":\"Invalid command\"}"
        );

        return;
    }

    // Add command to queue
    if (!commandQueue.enqueue(action)) {

        server.send(
            503,
            "application/json",
            "{\"success\":false,\"message\":\"Command queue full\"}"
        );

        return;
    }

    Serial.print("Command added to queue: ");
    Serial.println(action);

    // Process oldest queued command
    String queuedCommand;

    if (commandQueue.dequeue(queuedCommand)) {

        media.setCommand(queuedCommand);

        Serial.print("Processed command: ");
        Serial.println(media.getLastCommand());
    }

    // Send successful response
    server.send(
        200,
        "application/json",
        "{\"success\":true,\"command\":\""
        + media.getLastCommand() + "\"}"
    );
}

// ==================================================
// 8. SETUP FUNCTION
// ==================================================

void setup() {

    Serial.begin(115200);

    // Configure Wi-Fi Access Point
    WiFi.mode(WIFI_AP);

    WiFi.softAP(ssid, password);

    Serial.println();

    Serial.println("ESP32 Spotify Controller");

    Serial.print("IP address: ");

    Serial.println(WiFi.softAPIP());

    // Register HTTP endpoints
    server.on("/", handleRoot);

    server.on("/status", handleStatus);

    server.on("/control", handleControl);

    // Start HTTP server
    server.begin();

    Serial.println("Web server started");

    Serial.println("Media Controller initialized");

    Serial.println("Command Queue initialized");
}

// ==================================================
// 9. MAIN LOOP
// ==================================================

void loop() {

    // Handle incoming HTTP requests
    server.handleClient();
}
