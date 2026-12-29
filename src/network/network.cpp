
#include "network.h"
#include "../state/state.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <ESPmDNS.h>

static WiFiManager wm;
static WebServer server(80);
static bool serverStarted = false;


// ========================================
// ROUTES HTTP
// ========================================

static void setupRoutes() {

    // Page d'accueil
    server.on("/", HTTP_GET, []() {

        Serial.println("[HTTP] GET /");

        server.send(200, "text/html",
            "<h1>app maison</h1>"
            "<p>ESP32 connected!</p>"
            "<a href='/api/state'>House state</a>"
        );
    });


    // Test de communication
    server.on("/api/ping", HTTP_GET, []() {

        server.send(200, "text/plain", "pong");
    });


    // Recuperation de l'etat de la maison
    server.on("/api/state", HTTP_GET, []() {

        String json = "{";

        json += "\"lux\":" + String(house.lux);
        json += ",\"voltage\":" + String(house.voltage);
        json += ",\"current\":" + String(house.current);
        json += ",\"power\":" + String(house.power);

        json += ",\"light\":";
        json += (house.light ? "true" : "false");

        json += ",\"shutter\":" + String(house.shutter);

        json += ",\"mode\":\"";
        json += (house.mode == Mode::AUTO ? "auto" : "manual");

        json += "\"}";

        server.send(200, "application/json", json);
    });


    // Modification du mode
    server.on("/api/mode", HTTP_POST, []() {

        String mode = server.arg("mode");

        if (mode == "auto") {
            house.mode = Mode::AUTO;
        }
        else if (mode == "manual") {
            house.mode = Mode::MANUAL;
        }
        else {
            server.send(400, "text/plain", "Invalid mode");
            return;
        }

        server.send(200, "text/plain", "OK");
    });


    // Commande de la lumiere
    server.on("/api/light", HTTP_POST, []() {

        if (house.mode != Mode::MANUAL) {
            server.send(409, "text/plain", "Auto mode active");
            return;
        }

        String value = server.arg("value");

        if (value != "0" && value != "1") {
            server.send(400, "text/plain", "Invalid value");
            return;
        }

        house.light = (value == "1");

        server.send(200, "text/plain", "OK");
    });


    // Commande des volets
    server.on("/api/shutter", HTTP_POST, []() {

        if (house.mode != Mode::MANUAL) {
            server.send(409, "text/plain", "Auto mode active");
            return;
        }

        String value = server.arg("value");

        if (value.length() == 0) {
            server.send(400, "text/plain", "Missing value");
            return;
        }

        for (unsigned int i = 0; i < value.length(); i++) {
            if (!isDigit(value[i])) {
                server.send(400, "text/plain", "Invalid value");
                return;
            }
        }

        long position = value.toInt();

        if (position < 0 || position > 100) {
            server.send(400, "text/plain", "Invalid position");
            return;
        }

        house.shutter = static_cast<int>(position);

        server.send(200, "text/plain", "OK");
    });


    // Route inconnue
    server.onNotFound([]() {

        server.send(404, "text/plain", "Not found");
    });
}


// ========================================
// INITIALISATION RESEAU
// ========================================

void initNetwork() {

    Serial.println("[NETWORK] Initialisation");

    WiFi.mode(WIFI_STA);

    wm.setConnectTimeout(15);
    wm.setConfigPortalTimeout(120);

    bool connected = wm.autoConnect(
        "SmartHome-Setup",
        "Maison1234"
    );

    if (!connected) {

        Serial.println("[NETWORK] Connection failed");
        return;
    }

    Serial.println("[NETWORK] WiFi connected");

    Serial.print("[NETWORK] SSID: ");
    Serial.println(WiFi.SSID());

    Serial.print("[NETWORK] IP: ");
    Serial.println(WiFi.localIP());

    Serial.print("[NETWORK] RSSI: ");
    Serial.println(WiFi.RSSI());

    // Configuration des routes HTTP
    setupRoutes();

    // Demarrage du serveur
    server.begin();
    serverStarted = true;

    Serial.println("[HTTP] Server started on port 80");

    // Configuration du nom local
    if (MDNS.begin("smarthome")) {

        MDNS.addService("http", "tcp", 80);

        Serial.println("[MDNS] smarthome.local");
    }
}


// ========================================
// MISE A JOUR RESEAU
// ========================================

void updateNetwork() {

    if (serverStarted) {
        server.handleClient();
    }
}
