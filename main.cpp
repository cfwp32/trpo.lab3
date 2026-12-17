#include "crow.h"
#include <string>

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
    crow::SimpleApp app;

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

    app.port(18080).multithreaded().run();
}