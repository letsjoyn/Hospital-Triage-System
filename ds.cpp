#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <winsock2.h> // Standard Windows Networking
#include <windows.h>

#pragma comment(lib,"ws2_32.lib") // For Visual Studio compatibility

using namespace std;

// --- YOUR PRIORITY QUEUE LOGIC (UNCHANGED) ---
const int MAX_PATIENTS = 100;

struct Patient {
    string name;
    int severity;
    int arrivalOrder;
};

class PriorityQueue {
private:
    Patient heap[MAX_PATIENTS];
    int size;

    bool has_higher_priority(int a_idx, int b_idx) {
        if (heap[a_idx].severity != heap[b_idx].severity) {
            return heap[a_idx].severity > heap[b_idx].severity;
        }
        return heap[a_idx].arrivalOrder < heap[b_idx].arrivalOrder;
    }

    void heapify_up(int i) {
        int parent = (i - 1) / 2;
        while (i > 0 && has_higher_priority(i, parent)) {
            Patient temp = heap[i];
            heap[i] = heap[parent];
            heap[parent] = temp;
            i = parent;
            parent = (i - 1) / 2;
        }
    }

    void heapify_down(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int max_idx = i;

            if (left < size && has_higher_priority(left, max_idx)) max_idx = left;
            if (right < size && has_higher_priority(right, max_idx)) max_idx = right;

            if (max_idx == i) break;

            Patient temp = heap[i];
            heap[i] = heap[max_idx];
            heap[max_idx] = temp;
            i = max_idx;
        }
    }

public:
    PriorityQueue() { size = 0; }

    void push(string name, int severity, int arrival_counter) {
        if (size >= MAX_PATIENTS) return;
        Patient p;
        p.name = name;
        p.severity = severity;
        p.arrivalOrder = arrival_counter;
        heap[size] = p;
        heapify_up(size);
        size++;
    }

    bool pop(Patient &out) {
        if (size == 0) return false;
        out = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapify_down(0);
        return true;
    }

      string getJSON() const {
        string json = "[";
        for (int i = 0; i < size; i++) {
            json += "{\"name\": \"" + heap[i].name + "\",";
            json += "\"severity\": " + to_string(heap[i].severity) + ",";
            json += "\"arrivalOrder\": " + to_string(heap[i].arrivalOrder) + "}";
            if (i < size - 1) json += ",";
        }
        json += "]";
        return json;
    }
};

PriorityQueue pq;
int arrival_counter = 0;

// --- SIMPLE SERVER LOGIC (NO LIBRARIES REQUIRED) ---
void sendResponse(SOCKET clientSocket, string body) {
    string header = "HTTP/1.1 200 OK\r\n"
                    "Content-Type: application/json\r\n"
                    "Access-Control-Allow-Origin: *\r\n"
                    "Content-Length: " + to_string(body.length()) + "\r\n"
                    "Connection: close\r\n\r\n";
    string total = header + body;
    send(clientSocket, total.c_str(), total.length(), 0);
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "Failed to init winsock" << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 10);

    cout << "Server started on http://localhost:8080" << endl;

    while (true) {
        SOCKET client = accept(serverSocket, NULL, NULL);
        char buffer[1024] = {0};
        recv(client, buffer, 1024, 0);
        string request(buffer);

        // Simple manual parsing
        if (request.find("GET /list") != string::npos) {
            sendResponse(client, pq.getJSON());
        } 
        else if (request.find("GET /treat") != string::npos) {
            Patient p;
            if (pq.pop(p)) {
                string json = "{\"name\": \"" + p.name + "\", \"severity\": " + to_string(p.severity) + "}";
                sendResponse(client, json);
            } else {
                sendResponse(client, "null");
            }
        }
        else if (request.find("GET /add") != string::npos) {
            // Parse URL: /add?name=Bob&severity=5
            size_t namePos = request.find("name=");
            size_t sevPos = request.find("severity=");
            
            if (namePos != string::npos && sevPos != string::npos) {
                size_t nameEnd = request.find("&", namePos);
                string name = request.substr(namePos + 5, nameEnd - (namePos + 5));
                
                // Decode spaces from URL (%20) if necessary, simple version just works
                string sevStr = request.substr(sevPos + 9);
                int severity = atoi(sevStr.c_str());

                pq.push(name, severity, arrival_counter++);
                sendResponse(client, "{\"status\": \"success\"}");
            } else {
                 sendResponse(client, "{\"error\": \"invalid params\"}");
            }
        }
        else {
            sendResponse(client, "{}"); // Default response
        }

        closesocket(client);
    }

    WSACleanup();
    return 0;
}