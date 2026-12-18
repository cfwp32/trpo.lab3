#include <cstdlib>
#include "crow_all.h"
#include <string>
#include <unordered_map>
#include <chrono>
#include <mutex>

std::mutex rate_mutex;
std::unordered_map<std::string, std::pair<int, std::chrono::steady_clock::time_point>> request_counts;
const int MAX_REQUESTS_PER_MINUTE = 5;

struct RateLimitMiddleware {
    struct context {};

    void before_handle(crow::request& req, crow::response& res, context& ctx) {
        std::lock_guard<std::mutex> lock(rate_mutex);
        std::string ip = req.remote_ip_address;
        auto now = std::chrono::steady_clock::now();

        auto& entry = request_counts[ip];
        if (entry.first == 0 || now - entry.second > std::chrono::minutes(1)) {
            entry.first = 0;
            entry.second = now;
        }

        entry.first++;
        if (entry.first > MAX_REQUESTS_PER_MINUTE) {
            res.code = 429;
            res.body = "429 TOO MANY REQUESTS: Rate limit exceeded. Try again later.";
            res.end();
        }
    }

    void after_handle(crow::request& req, crow::response& res, context& ctx) {}
};

struct ForbiddenMiddleware {
    struct context {};

    void before_handle(crow::request& req, crow::response& res, context& ctx) {
        auto key = req.get_header_value("X-API-Key");
        if (key != "admin-secret-key-12345") {
            res.code = 403;
            res.body = "403 FORBIDDEN: Access denied. Admin API key required.";
            res.end();
        }
    }

    void after_handle(crow::request& req, crow::response& res, context& ctx) {}
};

int power_of_two_exponent(unsigned long long n) {
    if (n == 0) return -1;
    if ((n & (n - 1)) == 0) {
        int exp = 0;
        while (n > 1) { n >>= 1; ++exp; }
        return exp;
    }
    return -1;
}

int main() {
    crow::App<ForbiddenMiddleware, RateLimitMiddleware> app;

    CROW_ROUTE(app, "/power-of-two")
    ([](const crow::request& req) {
        auto n_str = req.url_params.get("n");
        if (!n_str) {
            return crow::response(400, "missing parameter: n");
        }

        unsigned long long n;
        try {
            size_t pos;
            n = std::stoull(n_str, &pos);
            if (pos != std::string(n_str).size()) {
                return crow::response(400, "invalid unsigned integer");
            }
        } catch (...) {
            return crow::response(400, "invalid unsigned integer");
        }

        int exp = power_of_two_exponent(n);
        crow::json::wvalue res;
        res["input"] = n;

        if (exp >= 0) {
            res["result"] = exp;
            res["message"] = std::to_string(n) + " = 2^" + std::to_string(exp);
        } else {
            res["result"] = "не является степенью двойки";
        }

        return crow::response(res);
    });

    int port = 18080;
if (const char* env_port = std::getenv("PORT")) {
    port = std::atoi(env_port);
}
app.port(port).multithreaded().run();
}