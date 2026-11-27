//
// Created by catac_07fjpav on 11/26/2026.
//

#ifndef PROJECT3_DATAVALIDATION_H
#define PROJECT3_DATAVALIDATION_H
#pragma once
#include <string>
#include <vector>
using namespace std;

class DataValidation {
public:
    static bool isValidUFID(const string& id);         // exactly 8 digits
    static bool isValidName(const string& name);       // letters and spaces only
    static bool isValidClassCode(const string& code);  // 3 capital letters + 4 digits
    static bool isInteger(const string& s);            // safe to pass to stoi
    static bool isValidClassCount(int n);                   // 1 to 6
    static bool hasValidArguments(const vector<string>& tokens);  // every command except insert
    static bool isValidInsert(const string& command);                  // insert needs the raw line
    DataValidation() = delete;   // nobody should instantiate this
};


#endif //PROJECT3_DATAVALIDATION_H