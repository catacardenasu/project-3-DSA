#pragma once
//
// Created by catac_07fjpav on 11/26/2026.
//

#ifndef PROJECT3_DATAVALIDATION_H
#define PROJECT3_DATAVALIDATION_H
#include <string>
#include <vector>
#include <regex>
using namespace std;

class DataValidation {
public:
    static bool isValidUFID(const string& id) {
        static const regex rules(R"(\d{8})");
        return std::regex_match(id, rules);
    }
    static bool isValidName(const string& name) {
        static const regex rules(R"([A-Za-z ]+)");
        return regex_match(name, rules);
    }
    static bool isValidClassCode(const string& code) {
        static const regex rules(R"([A-Z]{3}\d{4})");
        return regex_match(code, rules);
    }
    static bool isInteger(const string& s) {
        static const regex rules(R"(\d{1,9})");
        return regex_match(s, rules);
    }
    static bool isValidClassCount(int n) {
        return n >= 1 && n <= 6;
    }
    static bool hasValidArguments(const vector<string>& tokens) {
        const string& cmd = tokens[0];
        int argCount = tokens.size() - 1;

        if (cmd == "remove" || cmd == "removeClass" || cmd == "printShortestEdges" || cmd == "printStudentZone" || cmd == "verifySchedule")
            return argCount == 1;

        if (cmd == "dropClass")
            return argCount == 2;

        if (cmd == "replaceClass")
            return argCount == 3;

        if (cmd == "checkEdgeStatus" || cmd == "isConnected")
            return argCount == 2 && isInteger(tokens[1]) && isInteger(tokens[2]);

        if (cmd == "toggleEdgesClosure") {
            if (argCount < 1 || !isInteger(tokens[1])) return false;
            auto n = stoi(tokens[1]);
            if (argCount != 1 + 2 * n)
                return false;
            for (int i = 2; i < tokens.size(); i++)
                if (!isInteger(tokens[i]))
                    return false;
            return true;
        }

        return false;
    }
    static bool isValidInsert(const string& command) {
        size_t q1 = command.find('"');
        if (q1 == string::npos) return false;
        size_t q2 = command.find('"', q1 + 1);
        if (q2 == string::npos) return false;

        // split everything after the closing quote
        string rest = command.substr(q2 + 1);
        vector<string> args;
        string token;
        for (char c : rest) {
            if (c == ' ' || c == '\t' || c == '\r') {
                if (!token.empty()) {
                    args.push_back(token);
                    token.clear();
                }
            } else {
                token += c;
            }
        }
        if (!token.empty())
            args.push_back(token);

        if (args.size() < 3 || !isInteger(args[1]) || !isInteger(args[2]))
            return false;
        int n = stoi(args[2]);
        if (!isValidClassCount(n))
            return false;
        return args.size() == 3 + n;
    }
    DataValidation() = delete;
};


#endif //PROJECT3_DATAVALIDATION_H