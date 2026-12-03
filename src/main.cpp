
/**
 * @file main.cpp
 * @brief ESP32-based Wi-Fi Audio Control System.
 *
 * @details
 * Configures the ESP32 as a Wi-Fi Access Point and
 * starts an HTTP web server on port 80.
 *
 * Supported endpoints:
 * 1. "/"        - Checks server status.
 * 2. "/status"  - Returns system status and last command.
 * 3. "/control" - Receives and validates media commands.
 *
 * Supported commands:
 * Play, Pause, Next, Previous
 *
 * @author Project Development Team
 * @version 2.0
 * @date December 2026
 */

#include <WiFi.h>
#include <WebServer.h>

// --------------------------------------------------
// Wi-Fi Access Point Configuration
// --------------------------------------------------

const char* ssid = "ESP32_Audio_Analyser";
const char* password = "ESP32audio123";

// --------------------------------------------------
// HTTP Web Server Configuration
// --------------------------------------------------

WebServer server(80);

// --------------------------------------------------
// Media Controller Class
// --------------------------------------------------

/**
 * @class MediaController
 * @brief Manages media-control commands.
 *
 * Demonstrates:
 * - Class and object
 * - Encapsulation
 * - Public and private members
 */

class MediaController {

private:

    // Stores the latest accepted command.
    String lastCommand = "NONE";

public:

    /**
     * @brief Validates the requested command.
     * @param action Command received from the dashboard.
     * @return true if valid, otherwise false.
     */
    bool isValidCommand(String action) {

        return (
            action == "play" ||
            action == "pause" ||
            action == "next" ||
            action == "previous"
        );
    }

    /**
     * @brief Stores the accepted command.
     * @param action Valid media-control command.
     */
    void setCommand(String action) {

        lastCommand = action;
    }

    /**
     * @brief Returns the latest accepted command.
     * @return Most recently accepted command.
     */
    String getLastCommand() {

        return lastCommand;
    }
};

// --------------------------------------------------
// Media Controller Object
// --------------------------------------------------

MediaController media;

// --------------------------------------------------
// HTTP Request Handler Functions
// --------------------------------------------------

/**
 * @brief Handles requests to the root endpoint.
 */
void handleRoot() {

    server.send(
        200,
        "text/plain",
        "ESP32 Spotify Controller RUNNING"
    );
}

/**
 * @brief Returns the current system status.
 */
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

/**
 * @brief Receives and validates media-control commands.
 */
void handleControl() {

    // Check whether the action parameter is available.
    if (!server.hasArg("action")) {

        server.send(
            400,
            "text/plain",
            "Missing action"
        );

        return;
    }

    // Read the requested action.
    String action = server.arg("action");

    // Convert command into lowercase.
    action.toLowerCase();

    // Validate command using MediaController class.
    if (media.isValidCommand(action)) {

        // Store the accepted command.
        media.setCommand(action);

        // Display received command.
        Serial.print("Received command: ");
        Serial.println(media.getLastCommand());

        // Send successful JSON response.
        server.send(
            200,
            "application/json",
            "{\"success\":true,\"command\":\""
            + media.getLastCommand() + "\"}"
        );

    } else {

        // Reject unsupported commands.
        server.send(
            400,
            "application/json",
            "{\"success\":false,\"message\":\"Invalid command\"}"
        );
    }
}

// --------------------------------------------------
// System Initialization
// --------------------------------------------------

/**
 * @brief Initializes ESP32 and HTTP web server.
 */
void setup() {

    // Initialize Serial Monitor.
    Serial.begin(115200);

    // Configure ESP32 as Wi-Fi Access Point.
    WiFi.mode(WIFI_AP);

    // Start wireless network.
    WiFi.softAP(ssid, password);

    // Display startup information.
    Serial.println();
    Serial.println("ESP32 Spotify Controller");

    // Display Access Point IP address.
    Serial.print("IP address: ");
    Serial.println(WiFi.softAPIP());

    // Register HTTP endpoints.
    server.on("/", handleRoot);
    server.on("/status", handleStatus);
    server.on("/control", handleControl);

    // Start HTTP server.
    server.begin();

    Serial.println("Web server started");
}

// --------------------------------------------------
// Main Execution Loop
// --------------------------------------------------

/**
 * @brief Continuously processes HTTP requests.
 */
void loop() {

    server.handleClient();
}
