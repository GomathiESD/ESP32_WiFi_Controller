
/**
 * @file main.cpp
 * @brief ESP32 Wi-Fi Audio Control System.
 *
 * Features:
 * - Wi-Fi Access Point
 * - HTTP Web Server
 * - Media Controller using OOP
 * - FIFO Command Queue
 * - LIFO Command History Stack
 *
 * Supported commands:
 * Play, Pause, Next, Previous
 *
 * @version 4.0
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

    bool isValidCommand(String action) {

        return (
            action == "play" ||
            action == "pause" ||
            action == "next" ||
            action == "previous"
        );
    }

    void setCommand(String action) {

        lastCommand = action;
    }

    String getLastCommand() {

        return lastCommand;
    }
};

// ==================================================
// 4. COMMAND QUEUE (FIFO)
// ==================================================

class CommandQueue {

private:

    static const int MAX_SIZE = 10;

    String commands[MAX_SIZE];

    int front = 0;
    int rear = -1;
    int count = 0;

public:

    bool enqueue(String command) {

        if (isFull()) {
            return false;
        }

        rear = (rear + 1) % MAX_SIZE;

        commands[rear] = command;

        count++;

        return true;
    }

    bool dequeue(String &command) {

        if (isEmpty()) {
            return false;
        }

        command = commands[front];

        front = (front + 1) % MAX_SIZE;

        count--;

        return true;
    }

    bool isEmpty() {

        return count == 0;
    }

    bool isFull() {

        return count == MAX_SIZE;
    }

    int size() {

        return count;
    }
};

// ==================================================
// 5. COMMAND HISTORY STACK (LIFO)
// ==================================================

class CommandStack {

private:

    static const int MAX_SIZE = 10;

    String history[MAX_SIZE];

    int top = -1;

public:

    bool push(String command) {

        if (isFull()) {
            return false;
        }

        history[++top] = command;

        return true;
    }

    bool pop(String &command) {

        if (isEmpty()) {
            return false;
        }

        command = history[top--];

        return true;
    }

    String peek() {

        if (isEmpty()) {
            return "EMPTY";
        }

        return history[top];
    }

    bool isEmpty() {

        return top == -1;
    }

    bool isFull() {

        return top == MAX_SIZE - 1;
    }
};

// ==================================================
// 6. CREATE OBJECTS
// ==================================================

MediaController media;

CommandQueue commandQueue;

CommandStack commandHistory;

// ==================================================
// 7. ROOT ENDPOINT
// ==================================================

void handleRoot() {

    server.send(
        200,
        "text/plain",
        "ESP32 Spotify Controller RUNNING"
    );
}

// ==================================================
// 8. STATUS ENDPOINT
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
// 9. CONTROL ENDPOINT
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

    // Add command to FIFO queue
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

        // Update current command
        media.setCommand(queuedCommand);

        // Store command in LIFO history stack
        if (!commandHistory.push(queuedCommand)) {

            Serial.println("Command history stack full");
        }

        Serial.print("Processed command: ");
        Serial.println(media.getLastCommand());

        Serial.print("Latest history command: ");
        Serial.println(commandHistory.peek());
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
// 10. SYSTEM INITIALIZATION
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

    Serial.println("Command History Stack initialized");
}

// ==================================================
// 11. MAIN EXECUTION LOOP
// ==================================================

void loop() {

    server.handleClient();
}
