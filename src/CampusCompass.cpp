#include "CampusCompass.h"
#include "DataValidation.h"

#include <string>

using namespace std;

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

}

string CampusCompass::removeClass(const string &classCode) {
}

string CampusCompass::toggleEdgesClosure(const vector<pair<int, int>> &edges) {
}

string CampusCompass::checkEdgeStatus(int location1, int location2) {
}

string CampusCompass::isConnected(int location1, int location2) {
    if (graph.stPath(location1, location2)) {
        return "successful";
    }
    return "unsuccessful";
}

string CampusCompass::printShortestEdges(const string &id) {

}

string CampusCompass::printStudentZone(const string &id) {
}


CampusCompass::CampusCompass() {
    // initialize your object
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    // return boolean based on whether parsing was successful or not
    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}
