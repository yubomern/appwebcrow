#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Broker & credentials from user's message
const char* BROKER_TCP = "voip.alip.be";
const int   BROKER_PORT = 1886;
const char * BROKER_HOST = "163.172.99.182";
const string USERNAME = "sdkf1";
const string PASSWORD = "SdkF1sdkf1";

// Sender credentials (to publish)
const string SENDER_PASS = "aP5kMob$$ile";      // as provided
const string SENDER_LOGIN = "salt_apkmobile";   // as provided

// Topics - change as needed
const string SUBSCRIBE_TOPIC = "test/incoming";
const string PUBLISH_TOPIC   = "test/outgoing";

// Utility: encode MQTT "remaining length" using variable length encoding
vector<uint8_t> encode_remaining_length(int length) {
    vector<uint8_t> out;
    do {
        uint8_t byte = length % 128;
        length /= 128;
        if (length > 0) byte |= 0x80;
        out.push_back(byte);
    } while (length > 0);
    return out;
}

// Write a 2-byte big-endian short
void write_uint16(vector<uint8_t>& buf, uint16_t v) {
    buf.push_back((v >> 8) & 0xFF);
    buf.push_back(v & 0xFF);
}

// Append MQTT UTF-8 string (2-byte length + bytes)
void write_mqtt_string(vector<uint8_t>& buf, const string& s) {
    write_uint16(buf, (uint16_t)s.size());
    buf.insert(buf.end(), s.begin(), s.end());
}

// Build CONNECT packet (MQTT 3.1.1)
vector<uint8_t> build_connect_packet(const string& client_id,
                                     const string& username,
                                     const string& password,
                                     uint16_t keepalive = 60) {
    vector<uint8_t> payload;

    // Protocol Name "MQTT"
    write_mqtt_string(payload, "MQTT");
    // Protocol Level 4 (3.1.1)
    payload.push_back(0x04);
    // Connect Flags
    uint8_t connect_flags = 0;
    connect_flags |= (1 << 1); // clean session = 1 (bit 1)
    if (!username.empty()) connect_flags |= (1 << 7);
    if (!password.empty()) connect_flags |= (1 << 6);
    payload.push_back(connect_flags);
    // Keepalive
    write_uint16(payload, keepalive);
    // Payload: Client ID
    write_mqtt_string(payload, client_id);
    // Username & Password
    if (!username.empty()) write_mqtt_string(payload, username);
    if (!password.empty()) write_mqtt_string(payload, password);

    // Fixed header
    vector<uint8_t> packet;
    uint8_t packet_type = 0x10; // CONNECT
    packet.push_back(packet_type);
    // remaining length
    vector<uint8_t> rem = encode_remaining_length((int)payload.size());
    packet.insert(packet.end(), rem.begin(), rem.end());
    // variable+payload
    packet.insert(packet.end(), payload.begin(), payload.end());
    return packet;
}

// Build SUBSCRIBE packet (QoS1) with packet id
vector<uint8_t> build_subscribe_packet(uint16_t packet_id, const string& topic, uint8_t qos = 0) {
    vector<uint8_t> payload;
    write_uint16(payload, packet_id);
    write_mqtt_string(payload, topic);
    payload.push_back(qos);

    vector<uint8_t> packet;
    uint8_t fixed = 0x82; // SUBSCRIBE, reserved bits 0010
    packet.push_back(fixed);
    vector<uint8_t> rem = encode_remaining_length((int)payload.size());
    packet.insert(packet.end(), rem.begin(), rem.end());
    packet.insert(packet.end(), payload.begin(), payload.end());
    return packet;
}

// Build PUBLISH packet (QoS 0 by default)
vector<uint8_t> build_publish_packet(const string& topic, const string& message, uint8_t qos = 0, uint16_t packet_id = 0) {
    vector<uint8_t> payload;
    write_mqtt_string(payload, topic);
    if (qos > 0) write_uint16(payload, packet_id);
    // message bytes
    payload.insert(payload.end(), message.begin(), message.end());

    vector<uint8_t> packet;
    uint8_t fixed = 0x30; // PUBLISH with QoS0, no flags set
    if (qos == 1) fixed = 0x32;
    else if (qos == 2) fixed = 0x34;
    packet.push_back(fixed);
    vector<uint8_t> rem = encode_remaining_length((int)payload.size());
    packet.insert(packet.end(), rem.begin(), rem.end());
    packet.insert(packet.end(), payload.begin(), payload.end());
    return packet;
}

// TCP connect to broker (returns socket fd or -1)
int tcp_connect(const char* host, int port) {
    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    char portstr[16];
    snprintf(portstr, sizeof(portstr), "%d", port);
    if (getaddrinfo(host, portstr, &hints, &res) != 0) {
        perror("getaddrinfo");
        return -1;
    }
    int sock = -1;
    for (struct addrinfo* p = res; p; p = p->ai_next) {
        sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock < 0) continue;
        if (connect(sock, p->ai_addr, p->ai_addrlen) == 0) {
            break; // connected
        }
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    return sock;
}

// Read exactly n bytes (or return false)
bool read_n(int fd, vector<uint8_t>& out, size_t n) {
    out.resize(n);
    size_t got = 0;
    while (got < n) {
        ssize_t r = recv(fd, out.data() + got, n - got, 0);
        if (r <= 0) return false;
        got += (size_t)r;
    }
    return true;
}

// Read one byte
bool read_byte(int fd, uint8_t &b) {
    ssize_t r = recv(fd, &b, 1, 0);
    return (r == 1);
}

// Read MQTT remaining length (variable encoding)
bool read_remaining_length(int fd, int &value) {
    value = 0;
    int multiplier = 1;
    uint8_t encoded;
    int count = 0;
    do {
        if (!read_byte(fd, encoded)) return false;
        value += (encoded & 127) * multiplier;
        multiplier *= 128;
        count++;
        if (count > 4) return false; // malformed
    } while (encoded & 128);
    return true;
}

// Append bytes to socket
bool send_all(int fd, const vector<uint8_t>& buf) {
    size_t sent = 0;
    while (sent < buf.size()) {
        ssize_t s = send(fd, buf.data() + sent, buf.size() - sent, 0);
        if (s <= 0) return false;
        sent += (size_t)s;
    }
    return true;
}

// Parse a PUBLISH packet buffer and extract topic+payload (for QoS 0/1)
bool parse_publish(const vector<uint8_t>& packet, string& topic, string& payload, uint8_t header_byte) {
    size_t idx = 0;
    // topic length
    if (packet.size() < 2) return false;
    uint16_t tlen = (packet[idx] << 8) | packet[idx+1];
    idx += 2;
    if (packet.size() < idx + tlen) return false;
    topic.assign((char*)(&packet[idx]), tlen);
    idx += tlen;
    // QoS - if QoS>0, read packet id (not used here)
    uint8_t qos = (header_byte & 0x06) >> 1;
    if (qos > 0) {
        if (packet.size() < idx + 2) return false;
        uint16_t pktid = (packet[idx] << 8) | packet[idx+1];
        (void)pktid;
        idx += 2;
    }
    // remaining is payload
    if (idx > packet.size()) return false;
    payload.assign((char*)(&packet[idx]), packet.size() - idx);
    return true;
}

int main() {
    cout << "Starting minimal MQTT client -> broker " << BROKER_HOST << ":" << BROKER_PORT << "\n";

    int sock = tcp_connect(BROKER_HOST, BROKER_PORT);
    if (sock < 0) {
        cerr << "Failed to connect to broker\n";
        return 1;
    }
    cout << "Connected to broker socket " << sock << "\n";

    // create client id
    pid_t pid = getpid();
    time_t t = time(nullptr);
    stringstream ss;
    ss << "cpp_client_" << pid << "_" << (t % 10000);
    string client_id = ss.str();

    // Build and send CONNECT
    vector<uint8_t> conn = build_connect_packet(client_id, USERNAME, PASSWORD, 60);
    if (!send_all(sock, conn)) {
        cerr << "Failed to send CONNECT\n";
        close(sock);
        return 1;
    }
    cout << "CONNECT sent (Client ID: " << client_id << ")\n";

    // Read CONNACK
    uint8_t byte1;
    if (!read_byte(sock, byte1)) {
        cerr << "Failed reading CONNACK\n";
        close(sock);
        return 1;
    }
    int rem_len = 0;
    if (!read_remaining_length(sock, rem_len)) {
        cerr << "Failed reading remaining length\n";
        close(sock);
        return 1;
    }
    vector<uint8_t> connack;
    if (!read_n(sock, connack, rem_len)) {
        cerr << "Failed to read CONNACK body\n";
        close(sock);
        return 1;
    }
    if (connack.size() >= 2 && connack[0] == 0x00) {
        uint8_t connack_rc = connack[1];
        if (connack_rc == 0x00) {
            cout << "CONNACK OK (connection accepted)\n";
        } else {
            cerr << "CONNACK returned error code: " << (int)connack_rc << "\n";
            close(sock);
            return 1;
        }
    } else {
        cerr << "Malformed CONNACK\n";
        close(sock);
        return 1;
    }

    // Build and send SUBSCRIBE (QoS 0 desired; packet id must be present)
    uint16_t sub_pktid = 1;
    vector<uint8_t> subpkt = build_subscribe_packet(sub_pktid, SUBSCRIBE_TOPIC, 0);
    if (!send_all(sock, subpkt)) {
        cerr << "Failed to send SUBSCRIBE\n";
        close(sock);
        return 1;
    }
    cout << "SUBSCRIBE sent to topic: " << SUBSCRIBE_TOPIC << "\n";

    // Optionally publish a message with the sender credentials
    string pub_payload = string("login:") + SENDER_LOGIN + " pass:" + SENDER_PASS;
    vector<uint8_t> pubpkt = build_publish_packet(PUBLISH_TOPIC, pub_payload, 0, 0);
    if (!send_all(sock, pubpkt)) {
        cerr << "Failed to publish sample payload\n";
    } else {
        cout << "PUBLISH sent to " << PUBLISH_TOPIC << " payload:[" << pub_payload << "]\n";
    }

    // Open file to append incoming messages
    FILE* out = fopen("received.txt", "a");
    if (!out) {
        cerr << "Failed to open received.txt for writing\n";
        close(sock);
        return 1;
    }

    // Simple loop: read incoming packets and handle PUBLISH + SUBACK
    cout << "Entering main loop. Incoming messages will be appended to received.txt\n";
    fd_set readfds;
    while (true) {
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        // timeout to allow simple keepalive / ctrl-c handling
        struct timeval tv;
        tv.tv_sec = 300; // 5 minutes
        tv.tv_usec = 0;
        int rv = select(sock + 1, &readfds, nullptr, nullptr, &tv);
        if (rv < 0) {
            perror("select");
            break;
        } else if (rv == 0) {
            // timeout - could send PINGREQ if implementing keepalive
            // we just continue
            continue;
        }
        if (FD_ISSET(sock, &readfds)) {
            // Read fixed header byte
            uint8_t header;
            if (!read_byte(sock, header)) {
                cerr << "Socket closed by broker or error\n";
                break;
            }
            // Read remaining length
            int rlen = 0;
            if (!read_remaining_length(sock, rlen)) {
                cerr << "Failed to parse remaining length\n";
                break;
            }
            vector<uint8_t> body;
            if (rlen > 0) {
                if (!read_n(sock, body, rlen)) {
                    cerr << "Failed to read body\n";
                    break;
                }
            }
            uint8_t packet_type = (header >> 4) & 0x0F;
            if (packet_type == 3) { // PUBLISH
                string topic, message;
                if (!parse_publish(body, topic, message, header)) {
                    cerr << "Failed to parse PUBLISH\n";
                } else {
                    // Save to file with timestamp
                    time_t now = time(nullptr);
                    struct tm tmnow;
                    localtime_r(&now, &tmnow);
                    char timestr[64];
                    strftime(timestr, sizeof(timestr), "%Y-%m-%d %H:%M:%S", &tmnow);
                    fprintf(out, "[%s] Topic: %s\n%s\n\n", timestr, topic.c_str(), message.c_str());
                    fflush(out);
                    cout << "Saved incoming message on topic '" << topic << "' to received.txt\n";
                }
            } else if (packet_type == 9) { // SUBACK
                cout << "Received SUBACK\n";
            } else if (packet_type == 13) { // PINGRESP
                cout << "PINGRESP\n";
            } else {
                // other packets (PUBACK(4), CONNACK(2 already handled), etc.)
                cout << "Received packet type: " << (int)packet_type << " (ignored)\n";
            }
        }
    }

    fclose(out);
    close(sock);
    cout << "Exiting.\n";
    return 0;
}
