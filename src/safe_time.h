#include <ctime>
#include <chrono>

inline std::tm safe_localtime(std::time_t t) {
    std::tm tm_buf{};
#if defined(_WIN32)
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    return tm_buf;

}