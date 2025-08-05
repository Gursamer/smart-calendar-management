#include "calendar.h"
#include <crow.h>
#include <json/json.h>
#include <fstream>
#include <mutex>
#include <sstream>

std::mutex calendar_mutex;
Calendar calendar;

// Helper function to load appointments from a JSON file
void load_appointments(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    Json::Value root;
    file >> root;
    file.close();

    for (const auto& appt : root) {
        unsigned int day = appt["day"].asUInt();
        unsigned int start = appt["start"].asUInt();
        unsigned int end = appt["end"].asUInt();
        std::string title = appt["title"].asString();
        calendar.add_appointment(day, start, end, title);
    }
}

// Helper function to save appointments to a JSON file
void save_appointments(const std::string& filename) {
    Json::Value root(Json::arrayValue);
    for (int day = 1; day <= 7; ++day) {
        auto appts = calendar.view_appointments(day);
        for (auto appt : appts) {
            Json::Value appt_json;
            appt_json["day"] = appt->get_day();
            appt_json["start"] = appt->get_start();
            appt_json["end"] = appt->get_end();
            appt_json["title"] = appt->get_title();
            root.append(appt_json);
        }
    }
    std::ofstream file(filename);
    file << root;
    file.close();
}

int main() {
    crow::SimpleApp app;

    const std::string storage_file = "appointments.json";

    // Load appointments on startup
    {
        std::lock_guard<std::mutex> lock(calendar_mutex);
        load_appointments(storage_file);
    }

    // GET /appointments - get all appointments
    CROW_ROUTE(app, "/appointments").methods("GET"_method)([]() {
        crow::response res;
        Json::Value root(Json::arrayValue);
        {
            std::lock_guard<std::mutex> lock(calendar_mutex);
            for (int day = 1; day <= 7; ++day) {
                auto appts = calendar.view_appointments(day);
                for (auto appt : appts) {
                    Json::Value appt_json;
                    appt_json["day"] = appt->get_day();
                    appt_json["start"] = appt->get_start();
                    appt_json["end"] = appt->get_end();
                    appt_json["title"] = appt->get_title();
                    root.append(appt_json);
                }
            }
        }
        Json::StreamWriterBuilder writer;
        std::string output = Json::writeString(writer, root);
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Content-Type", "application/json");
        res.write(output);
        res.end();
        return res;
    });

    // POST /appointments - add new appointment
    CROW_ROUTE(app, "/appointments").methods("POST"_method)([](const crow::request& req) {
        crow::response res;
        Json::CharReaderBuilder readerBuilder;
        Json::Value root;
        std::string errs;
        std::istringstream s(req.body);
        if (!Json::parseFromStream(readerBuilder, s, &root, &errs)) {
            res.code = 400;
            res.write("{\"error\":\"Invalid JSON\"}");
            res.end();
            return res;
        }
        unsigned int day = root.get("day", 0).asUInt();
        unsigned int start = root.get("start", 0).asUInt();
        unsigned int end = root.get("end", 0).asUInt();
        std::string title = root.get("title", "").asString();

        if (day == 0 || start == 0 || end == 0 || title.empty()) {
            res.code = 400;
            res.write("{\"error\":\"Missing required fields\"}");
            res.end();
            return res;
        }

        {
            std::lock_guard<std::mutex> lock(calendar_mutex);
            calendar.add_appointment(day, start, end, title);
            save_appointments(storage_file);
        }

        res.code = 201;
        res.write("{\"message\":\"Appointment added\"}");
        res.end();
        return res;
    });

    // OPTIONS for CORS preflight
    CROW_ROUTE(app, "/appointments").methods("OPTIONS"_method)([](crow::response& res) {
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type");
        res.end();
    });

    app.port(18080).multithreaded().run();
}
