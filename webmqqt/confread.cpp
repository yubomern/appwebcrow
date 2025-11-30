#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <array>
#include <thread>
#include <mutex>
#include <cstdio>

// Global mutex for thread-safe printing
std::mutex printMutex;

// Thread-safe print
void safePrint(const std::string &msg) {
    std::lock_guard<std::mutex> lock(printMutex);
    std::cout << msg << std::endl;
}

// Function using fgets + strcspn
void readFileFgets(const char *filename) {
    std::array<char, 256> buffer{};
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        safePrint("❌ Cannot open file.");
        return;
    }

    while (fgets(buffer.data(), buffer.size(), fp)) {
        // Remove newline using strcspn
        buffer[strcspn(buffer.data(), "\r\n")] = '\0';
        safePrint(std::string("📖 Read: ") + buffer.data());
    }
    fclose(fp);
}

// Function using istringstream for parsing
void parseData(const std::string &line) {
    std::istringstream iss(line);
    int id;
    double value;
    std::string name;

    if (iss >> id >> value >> name) {
        std::ostringstream out;
        out << "✅ Parsed: id=" << id << ", value=" << value << ", name=" << name;
        safePrint(out.str());
    } else {
        safePrint("⚠️ Could not parse line: " + line);
    }
}

// Function showing memmove usage
void useMemmove() {
    char text[20] = "ABCDEFG";
    safePrint(std::string("Before memmove: ") + text);
    // Safe overlapping move
    memmove(text + 2, text, 5);
    text[7] = '\0';
    safePrint(std::string("After memmove:  ") + text);
}

int main() {
    // 1. Read lines with fgets
    safePrint("=== 1️⃣ Read file using fgets ===");
    readFileFgets("data.txt");

    // 2. Parse example data with istringstream
    safePrint("\n=== 2️⃣ Parse with istringstream ===");
    parseData("101 23.5 Alice");
    parseData("202 99.1 Bob");
    parseData("Oops wrong data");

    // 3. Demonstrate memmove
    safePrint("\n=== 3️⃣ Demonstrate memmove ===");
    useMemmove();

    // 4. Demonstrate thread + mutex
    safePrint("\n=== 4️⃣ Thread safe printing ===");
    std::thread t1([] { safePrint("Thread 1 running"); });
    std::thread t2([] { safePrint("Thread 2 running"); });
    t1.join();
    t2.join();

    safePrint("\n🏁 Program complete.");
    return 0;
}
