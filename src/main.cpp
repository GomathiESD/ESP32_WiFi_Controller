
/**
 * @file main.cpp
 * @brief ESP32-based Wi-Fi Audio Control System.
 *
 * @details
 * This program configures the ESP32 as a Wi-Fi Access Point
 * and starts an HTTP web server on port 80.
 *
 * The server supports three endpoints:
 * 1. "/"       - Checks whether the ESP32 server is running.
 * 2. "/status" - Returns the current system status and last command.
 * 3. "/control" - Receives and validates media-control commands.
 *
 * Supported commands:
 * - Play
 * - Pause
 * - Next
 * - Previous
 *
 * @author Project Development Team
 * @version 1.0
 * @date December 2026
 */

#include <WiFi.h>
#include <WebServer.h>

// --------------------------------------------------
// Wi-Fi Access Point Configuration
// --------------------------------------------------

/** Wi-Fi network name created by the ESP32. */
const char* ssid = "ESP32_Audio_Analyser";

/** Password required to connect to the ESP32 network. */
const char* password = "ESP32audio123";

// --------------------------------------------------
// HTTP Web Server Configuration
// --------------------------------------------------

/** HTTP server instance operating on port 80. */
WebServer server(80);

/**
 * Stores the most recently accepted media-control command.
 * Initial value is NONE.
 */
String lastCommand = "NONE";

// --------------------------------------------------
// HTTP Request Handler Functions
// --------------------------------------------------

/**
 * @brief Handles requests to the root endpoint.
 *
 * Returns a message confirming that the ESP32
 * Spotify controller server is running.
 */
void handleRoot() {
  server.send(200, "text/plain",
              "ESP32 Spotify Controller RUNNING");
}

/**
 * @brief Returns the current ESP32 system status.
 *
 * Creates a JSON response containing the running
 * status and the most recently accepted command.
 */
void handleStatus() {
  String json =
      "{\"status\":\"RUNNING\",\"last_command\":\""
      + lastCommand + "\"}";

  server.send(200, "application/json", json);
}

/**
 * @brief Receives and validates media-control commands.
 *
 * Reads the action parameter from the HTTP request.
 * Converts the command to lowercase and checks whether
 * it is one of the supported commands.
 *
 * Valid commands:
 * play, pause, next and previous.
 *
 * Sends HTTP 200 for valid commands and HTTP 400
 * for missing or invalid commands.
 */
void handleControl() {

  // Check whether the action parameter is available.
  if (!server.hasArg("action")) {
    server.send(400, "text/plain", "Missing action");
    return;
  }

  // Read the requested action.
  String action = server.arg("action");

  // Convert the command into lowercase.
  action.toLowerCase();

  // Validate the supported media-control commands.
  if (action == "play" ||
      action == "pause" ||
      action == "next" ||
      action == "previous") {

    // Store the most recently accepted command.
    lastCommand = action;

    // Display the received command in Serial Monitor.
    Serial.print("Received command: ");
    Serial.println(lastCommand);

    // Send a successful JSON response.
    server.send(
        200,
        "application/json",
        "{\"success\":true,\"command\":\""
        + lastCommand + "\"}"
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
 * @brief Initializes the ESP32 and HTTP web server.
 *
 * Operations:
 * 1. Initializes serial communication.
 * 2. Configures Wi-Fi Access Point mode.
 * 3. Starts the ESP32 wireless network.
 * 4. Displays the assigned IP address.
 * 5. Registers the HTTP request handlers.
 * 6. Starts the web server.
 */
void setup() {

  // Initialize Serial Monitor at 115200 baud.
  Serial.begin(115200);

  // Configure ESP32 as a Wi-Fi Access Point.
  WiFi.mode(WIFI_AP);

  // Start the wireless network.
  WiFi.softAP(ssid, password);

  // Display startup information.
  Serial.println();
  Serial.println("ESP32 Spotify Controller");

  // Display the ESP32 Access Point IP address.
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  // Register HTTP endpoint handlers.
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/control", handleControl);

  // Start the HTTP web server.
  server.begin();

  Serial.println("Web server started");
}

// --------------------------------------------------
// Main Execution Loop
// --------------------------------------------------

/**
 * @brief Continuously handles incoming HTTP requests.
 *
 * This function is repeatedly executed after setup().
 * It checks for incoming client requests and dispatches
 * them to their registered handler functions.
 */
void loop() {

  // Process incoming HTTP client requests.
  server.handleClient();
}
