/*
#include <catch2/catch_test_macros.hpp>
#include <iostream>

// change if you choose to use a different header name
#include "CampusCompass.h"
#include "DataValidation.h"

using namespace std;

// the syntax for defining a test is below. It is important for the name to be
// unique, but you can group multiple tests with [tags]. A test can have
// [multiple][tags] using that syntax.
TEST_CASE("Commands that result in unsuccessful", "[unsuccessful]") {
  CampusCompass compass;
  REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

  SECTION("Name contains digits") {
    REQUIRE(DataValidation::isValidName("A11y") == false);
    REQUIRE(compass.ParseCommand(R"(insert "A11y" 45679999 1 1 COP3530)") == false);
  }

  SECTION("UFID is not 8 digits") {
    REQUIRE(DataValidation::isValidUFID("4567999") == false);
    REQUIRE(DataValidation::isValidUFID("456799999") == false);
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 4567999 1 1 COP3530)") == false);
  }

  SECTION("Class code is lowercase") {
    REQUIRE(DataValidation::isValidClassCode("cop3530") == false);
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 45679999 1 1 cop3530)") == false);
  }

  SECTION("N does not match the number of class codes") {
    REQUIRE(DataValidation::isValidInsert(R"(insert "Alice" 45679999 1 2 COP3530)") == false);
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 45679999 1 2 COP3530)") == false);
  }

  SECTION("More than 6 classes") {
    REQUIRE(DataValidation::isValidClassCount(7) == false);
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 45679999 1 7 COP3530 COP3502 COP3503 MAC2311 CDA3101 EEL3701 PHY2048)") == false);
  }

  SECTION("Missing argument") {
    REQUIRE(compass.ParseCommand("dropClass 45679999") == false);
  }
}

TEST_CASE("Edge cases", "[edge]") {
  CampusCompass compass;
  REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

  SECTION("Removing a student that doesn't exist") {
    REQUIRE(compass.remove("12345678") == "unsuccessful");
  }

  SECTION("Inserting a duplicate UFID") {
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 12345678 1 1 COP3530)") == true);
    REQUIRE(compass.ParseCommand(R"(insert "Misha" 12345678 1 1 COP3502)") == false);
  }

  SECTION("Dropping a class the student doesn't have") {
    REQUIRE(compass.ParseCommand(R"(insert "Cata" 12345678 1 1 COP3530)") == true);
    REQUIRE(compass.dropClass("12345678", "COP3502") == "unsuccessful");
  }

  SECTION("removeClass when no student has the class") {
    REQUIRE(compass.removeClass("MAC2311") == "unsuccessful");
  }

  SECTION("Checking an edge that doesn't exist") {
    REQUIRE(compass.checkEdgeStatus(1, 56) == "DNE");
  }
}

TEST_CASE("dropClass, removeClass, remove, and replaceClass", "[commands]") {
  CampusCompass compass;
  REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));
  REQUIRE(compass.ParseCommand(R"(insert "Cata" 11111111 1 2 COP3530 MAC2311)") == true);
  REQUIRE(compass.ParseCommand(R"(insert "Misha" 22222222 1 1 COP3530)") == true);

  SECTION("replaceClass") {
    REQUIRE(compass.replaceClass("11111111", "MAC2311", "CDA3101") == "successful");
    REQUIRE(compass.replaceClass("11111111", "MAC2311", "CDA3101") == "unsuccessful");   // no longer has MAC2311
  }

  SECTION("removeClass") {
    REQUIRE(compass.removeClass("COP3530") == "2");
    REQUIRE(compass.remove("22222222") == "unsuccessful");
  }

  SECTION("dropClass") {
    REQUIRE(compass.dropClass("22222222", "COP3530") == "successful");
    REQUIRE(compass.remove("22222222") == "unsuccessful");
  }

  SECTION("remove") {
    REQUIRE(compass.remove("11111111") == "successful");
    REQUIRE(compass.remove("11111111") == "unsuccessful");
  }
}

TEST_CASE("printShortestEdges before and after closing edges", "[shortest]") {
  CampusCompass compass;
  REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));


  REQUIRE(compass.ParseCommand(R"(insert "Cata" 11111111 1 1 PHY2049)") == true);

  SECTION("Reachable, then unreachable after closing 49 - 56") {
    REQUIRE(compass.printShortestEdges("11111111") == "Time For Shortest Edges: Cata\nPHY2049: 20");

    REQUIRE(compass.toggleEdgesClosure({{49, 56}}) == "successful");
    REQUIRE(compass.checkEdgeStatus(49, 56) == "closed");

    REQUIRE(compass.printShortestEdges("11111111") == "Time For Shortest Edges: Cata\nPHY2049: -1");
  }
}
*/