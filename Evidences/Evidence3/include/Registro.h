#ifndef REGISTRO_H
#define REGISTRO_H
using namespace std;

#include <string>
#include <cstdint>
#include <sstream>
#include <vector>

struct Registro {
    string month;
    int day = 0;
    int year = 0;
    string time;
    string ip;
    string message;

    uint32_t ipNum = 0;
    int monthNum = 0;
    string sortKey; // AAAAMMDDHHMMSS para desempates cronologicos rapidos

    static int monthToInt(const string& m) {
        if (m == "Jan") return 1;
        if (m == "Feb") return 2;
        if (m == "Mar") return 3;
        if (m == "Apr") return 4;
        if (m == "May") return 5;
        if (m == "Jun") return 6;
        if (m == "Jul") return 7;
        if (m == "Aug") return 8;
        if (m == "Sep") return 9;
        if (m == "Oct") return 10;
        if (m == "Nov") return 11;
        if (m == "Dec") return 12;
        return 0;
    }

    static bool parseIPv4(const string& ipStr, uint32_t& outIpNum) {
        stringstream ss(ipStr);
        string token;
        vector<int> octets;

        while (getline(ss, token, '.')) {
            if (token.empty()) return false;
            for (char c : token) {
                if (c < '0' || c > '9') return false;
            }
            try {
                int val = stoi(token);
                if (val < 0 || val > 255) return false;
                octets.push_back(val);
            } catch (...) {
                return false;
            }
        }

        if (octets.size() != 4) return false;

        outIpNum = (static_cast<uint32_t>(octets[0]) << 24) |
                   (static_cast<uint32_t>(octets[1]) << 16) |
                   (static_cast<uint32_t>(octets[2]) << 8)  |
                   (static_cast<uint32_t>(octets[3]));
        return true;
    }

    void buildDerivedFields() {
        monthNum = monthToInt(month);
        parseIPv4(ip, ipNum);

        string cleanTime;
        for (char c : time) {
            if (c != ':') cleanTime += c;
        }

        string mStr = (monthNum < 10 ? "0" : "") + to_string(monthNum);
        string dStr = (day < 10 ? "0" : "") + to_string(day);

        sortKey = to_string(year) + mStr + dStr + cleanTime;
    }

    string formattedLine() const {
        return month + " " + to_string(day) + " " + to_string(year) +
               " " + time + " " + ip + " " + message;
    }

    // Orden: 1) IP numerica, 2) fecha, 3) hora, 4) mensaje
    bool vieneAntesQue(const Registro& other) const {
        if (ipNum != other.ipNum) return ipNum < other.ipNum;
        if (sortKey != other.sortKey) return sortKey < other.sortKey;
        return message < other.message;
    }
};

#endif // REGISTRO_H