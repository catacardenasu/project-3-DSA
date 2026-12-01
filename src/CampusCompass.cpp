#include "CampusCompass.h"
#include "DataValidation.h"

#include <string>
#include <climits>
#include <sstream>
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

//helpers
vector<string> CampusCompass::split(const string& line) const {
    vector<string> tokens;
    string token;
    for (char c : line) {
        if (c == ' ' || c == '\t' || c == '\r') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}
void CampusCompass::parseInsert(const string& command, string& name, string& id, int& residenceId, vector<string>& classCodes){
    size_t q1 = command.find('"');
    size_t q2 = command.find('"', q1 + 1);
    name = command.substr(q1 + 1, q2 - q1 - 1);

    vector<string> args = split(command.substr(q2 + 1));
    id = args[0];
    residenceId = stoi(args[1]);
    int n = stoi(args[2]);
    classCodes.assign(args.begin() + 3, args.begin() + 3 + n);
}
vector<pair<int, int>> CampusCompass::parseToggle(const vector<string>& tokens) {
    int n = stoi(tokens[1]);
    vector<pair<int, int>> edges;
    for (int i = 0; i < n; i++) {
        edges.push_back({stoi(tokens[2 + 2 * i]), stoi(tokens[3 + 2 * i])});
    }
    return edges;
}
int CampusCompass::toMinutes(const string& time) const {
    return stoi(time.substr(0, 2)) * 60 + stoi(time.substr(3, 2));   // "10:40" -> 640
}
bool startsEarlier(const ClassInfo& a, const ClassInfo& b) {
    return a.startMinutes < b.startMinutes;
}

string CampusCompass::insert(const string &name, const string &id, int residenceId, const vector<string> &classCodes) {
    if (!DataValidation::isValidName(name) || !DataValidation::isValidUFID(id)) {
        return "unsuccessful";
    }

    //checking id
    if (students.find(id) != students.end()) {
        return "unsuccessful";
    }

    //checking each class code
    set<string> codes;
    for (const string& code : classCodes) {
        if (!DataValidation::isValidClassCode(code) || !classes.count(code)) {
            return "unsuccessful";
        }
        if (codes.find(code) != codes.end()) {
            return "unsuccessful";
        }
        codes.insert(code);
    }

    students[id] = Student{name, id, residenceId, codes};
    return "successful";
}

string CampusCompass::remove(const string &id) {
    if (!DataValidation::isValidUFID(id))
        return "unsuccessful";
    if (students.find(id) != students.end()) {
        students.erase(id);
        return "successful";
    }
    return "unsuccessful";
}

string CampusCompass::dropClass(const string &id, const string &classCode) {
    if (!DataValidation::isValidClassCode(classCode) || !DataValidation::isValidUFID(id)) {
        return "unsuccessful";
    }
    if (students.find(id) == students.end() || students[id].classes.find(classCode) == students[id].classes.end()) {
        return "unsuccessful";
    }
    students[id].classes.erase(classCode);
    if (students[id].classes.empty()) {
        students.erase(id);
    }
    return "successful";
}

string CampusCompass::replaceClass(const string &id, const string &oldCode, const string &newCode) {
    if (!DataValidation::isValidClassCode(newCode) || !DataValidation::isValidUFID(id)) {
        return "unsuccessful";
    }
    if (students[id].classes.find(newCode) != students[id].classes.end() || students[id].classes.find(oldCode) == students[id].classes.end()) {
        return "unsuccessful";
    }
    students[id].classes.erase(oldCode);
    students[id].classes.insert(newCode);
    return "successful";
}

string CampusCompass::removeClass(const string &classCode) {
    if (!DataValidation::isValidClassCode(classCode) || classes.find(classCode) == classes.end()) {
        return "unsuccessful";
    }
    int removed = 0;
    for (auto it = students.begin(); it != students.end();) {
        if (it->second.classes.find(classCode) != it->second.classes.end()) {
            it->second.classes.erase(classCode);
            removed++;
            if (it->second.classes.empty()) {
                it = students.erase(it);
                continue;
            }
        }
        ++it;
    }
    if (removed == 0) {
        return "unsuccessful";
    }
    return to_string(removed);
}

string CampusCompass::toggleEdgesClosure(const vector<pair<int, int>> &edges) {
    for (const auto& edge : edges) {
        graph.toggleEdge(edge.first, edge.second);
    }
    return "successful";
}

string CampusCompass::checkEdgeStatus(int location1, int location2) {
    if (graph.getEdge(location1, location2) == nullptr) {
        return "DNE";
    }
    if (graph.getEdge(location1, location2)->isOpen) {
        return "open";
    }
    return "closed";
}

string CampusCompass::isConnected(int location1, int location2) {
    if (graph.stPath(location1, location2)) {
        return "successful";
    }
    return "unsuccessful";
}

string CampusCompass::printShortestEdges(const string &id) {
    int source = students[id].residenceId;
    unordered_map<int, int> parent;
    unordered_map<int, int> distances = graph.dijkstra(source, parent);

    string output = "Time For Shortest Edges: " + students[id].name;
    for (const string& code : students[id].classes) {
        int location = classes.at(code).locationId;
        int time = -1;
        if (distances.count(location) && distances.at(location) != INT_MAX) {
            time = distances.at(location);
        }
        output += "\n" + code + ": " + to_string(time);
    }
    return output;

}

string CampusCompass::printStudentZone(const string &id) {
    unordered_map<int, int> parent;
    unordered_map<int, int> distance = graph.dijkstra(students[id].residenceId, parent);

    unordered_set<int> vertices;
    vertices.insert(students[id].residenceId);
    for (const string& code : students[id].classes) {
        int node = classes.at(code).locationId;
        if (!distance.count(node) || distance.at(node) == INT_MAX) {
            continue;
        }
        while (node != students[id].residenceId) {
            vertices.insert(node);
            node = parent.at(node);
        }
    }

    int cost = graph.mstCost(vertices);
    return "Student Zone Cost For " + students[id].name + ": " + to_string(cost);
}

string CampusCompass::verifySchedule(const string& id) {
    if (students.find(id) == students.end() || students.find(id)->second.classes.size() < 2) {
        return "unsuccessful";
    }
    const Student& student = students.find(id)->second;

    vector<pair<int, string>> schedule;
    for (const string& code : student.classes) {
        schedule.push_back({classes.at(code).startMinutes, code});
    }
    sort(schedule.begin(), schedule.end());

    string output = "Schedule Check for " + student.name + ":";
    for (int i = 0; i + 1 < schedule.size(); i++) {
        string& currentCode = schedule[i].second;
        string& nextCode = schedule[i + 1].second;
        const ClassInfo& current = classes.at(currentCode);
        const ClassInfo& next = classes.at(nextCode);

        int gap = next.startMinutes - current.endMinutes;
        unordered_map<int, int> parent;
        unordered_map<int, int> distances = graph.dijkstra(current.locationId, parent);
        bool reachable = distances.count(next.locationId) && distances.at(next.locationId) != INT_MAX;
        string status = "unsuccessful";
        if (reachable && distances.at(next.locationId) <= gap) {
            status = "successful";
        }
        output += "\n" + currentCode + " - " + nextCode + ": " + status;
    }
    return output;
}


CampusCompass::CampusCompass() {
    // initialize your object
}

bool CampusCompass::ParseCSV(const string& edges_filepath, const string& classes_filepath) {
    fstream fin;
    string line, word;
    vector<string> row;

    fin.open(edges_filepath, ios::in);
    if (!fin.is_open()) {
        return false;
    }
    getline(fin, line);
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        row.clear();
        stringstream s(line);
        while (getline(s, word, ',')) {
            row.push_back(word);
        }
        graph.addEdge(stoi(row[0]), stoi(row[1]), stoi(row[4]), row[2], row[3]);
    }
    fin.close();

    fin.open(classes_filepath, ios::in);
    if (!fin.is_open()) {
        return false;
    }
    getline(fin, line);
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        row.clear();
        stringstream s(line);
        while (getline(s, word, ',')) {
            row.push_back(word);
        }
        classes[row[0]] = ClassInfo{row[0], stoi(row[1]), toMinutes(row[2]), toMinutes(row[3])};
    }
    fin.close();

    return true;
}

bool CampusCompass::ParseCommand(const string& command) {
    static const unordered_set<string> validCommands = {"insert", "remove", "dropClass", "replaceClass", "removeClass", "toggleEdgesClosure", "checkEdgeStatus", "isConnected", "printShortestEdges", "printStudentZone", "verifySchedule"};

    vector<string> tokens = split(command);
    string result = "unsuccessful";

    bool isValid = !tokens.empty() && validCommands.count(tokens[0]);
    if (isValid) {
        if (tokens[0] == "insert") {
            isValid = DataValidation::isValidInsert(command);
        } else {
            isValid = DataValidation::hasValidArguments(tokens);
        }
    }

    if (isValid) {
        const string& cmd = tokens[0];
        if (cmd == "insert") {
            string name, id;
            int residenceId = 0;
            vector<string> classCodes;
            parseInsert(command, name, id, residenceId, classCodes);
            result = insert(name, id, residenceId, classCodes);
        } else if (cmd == "remove") {
            result = remove(tokens[1]);
        } else if (cmd == "dropClass") {
            result = dropClass(tokens[1], tokens[2]);
        } else if (cmd == "replaceClass") {
            result = replaceClass(tokens[1], tokens[2], tokens[3]);
        } else if (cmd == "removeClass") {
            result = removeClass(tokens[1]);
        } else if (cmd == "toggleEdgesClosure") {
            result = toggleEdgesClosure(parseToggle(tokens));
        } else if (cmd == "checkEdgeStatus") {
            result = checkEdgeStatus(stoi(tokens[1]), stoi(tokens[2]));
        } else if (cmd == "isConnected") {
            result = isConnected(stoi(tokens[1]), stoi(tokens[2]));
        } else if (cmd == "printShortestEdges") {
            result = printShortestEdges(tokens[1]);
        } else if (cmd == "printStudentZone") {
            result = printStudentZone(tokens[1]);
        }
    }

    cout << result << endl;
    return result != "unsuccessful";
}
