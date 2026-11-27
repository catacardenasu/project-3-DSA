//
// Created by catac_07fjpav on 11/26/2026.
//

#include "DataValidation.h"
#include <regex>
using namespace std;

bool DataValidation::isValidUFID(const string& id) {
    static const regex rules(R"(\d{8})");
    return std::regex_match(id, rules);
}

bool DataValidation::isValidName(const string& name) {
    static const regex rules(R"([A-Za-z ]+)");
    return regex_match(name, rules);
}

bool DataValidation::isValidClassCode(const string& code) {
    static const regex rules(R"([A-Z]{3}\d{4})");      // e.g. COP3530
    return regex_match(code, rules);
}

bool DataValidation::isInteger(const string& s) {
    static const regex rules(R"(\d{1,9})");            // up to 9 digits so stoi can't overflow
    return regex_match(s, rules);
}

bool DataValidation::isValidClassCount(int n) {
    return n >= 1 && n <= 6;                                  // a plain number check, no regex needed
}

bool DataValidation::hasValidArguments(const vector<string>& tokens) {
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
            return false;          // N, then exactly N pairs
        for (int i = 2; i < tokens.size(); i++)
            if (!isInteger(tokens[i]))
                return false;
        return true;
    }

    return false;   // unknown command (shouldn't happen once the name has been checked)
}

bool DataValidation::isValidInsert(const string &command) {
    size_t q1 = command.find('"');
    if (q1 == string::npos) return false;
    size_t q2 = command.find('"', q1 + 1);
    if (q2 == string::npos) return false;

    // split everything after the closing quote
    istringstream rest(command.substr(q2 + 1));
    vector<string> args;
    string token;
    for (char c : rest) {                 // `rest` is the text following the name
        if (c == ' ' || c == '\t' || c == '\r') {
            if (!token.empty()) {          // end of a word
                args.push_back(token);
                token.clear();
            }
        } else {
            token += c;                    // build up the current word
        }
    }
    if (!token.empty()) args.push_back(token);

    // UFID, residence, N, then N class codes
    if (args.size() < 3 || !isInteger(args[1]) || !isInteger(args[2])) return false;
    int n = stoi(args[2]);
    if (!isValidClassCount(n)) return false;
    return args.size() == 3 + n;
}