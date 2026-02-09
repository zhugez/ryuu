#pragma once

#include <string>
#include <vector>

// ── Trivia questions ─────────────────────────────────────────────────────

struct TriviaQuestion {
    std::string question;
    std::vector<std::string> options;  // 4 options
    int correct;  // 0-3 index
};

inline const std::vector<TriviaQuestion> trivia_questions = {
    {"What does HTML stand for?",
     {"Hyper Text Markup Language", "High Tech Modern Language",
      "Hyper Transfer Markup Language", "Home Tool Markup Language"}, 0},
    {"Which language is used for styling web pages?",
     {"HTML", "JQuery", "CSS", "XML"}, 2},
    {"What does CPU stand for?",
     {"Central Process Unit", "Central Processing Unit",
      "Computer Personal Unit", "Central Processor Unifier"}, 1},
    {"What is the time complexity of binary search?",
     {"O(n)", "O(n log n)", "O(log n)", "O(1)"}, 2},
    {"Which data structure uses LIFO?",
     {"Queue", "Stack", "Array", "Linked List"}, 1},
    {"What does SQL stand for?",
     {"Structured Query Language", "Simple Query Language",
      "Standard Query Logic", "System Query Language"}, 0},
    {"Which of these is NOT a programming language?",
     {"Python", "Java", "HTML", "C++"}, 2},
    {"What is the output of: print(type(None)) in Python?",
     {"<class 'bool'>", "<class 'NoneType'>",
      "<class 'int'>", "<class 'str'>"}, 1},
    {"What does API stand for?",
     {"Application Programming Interface", "Applied Program Integration",
      "Application Process Integration", "Automated Programming Interface"}, 0},
    {"In Git, what command creates a new branch?",
     {"git new", "git branch", "git create", "git init"}, 1},
    {"What is the default port for HTTP?",
     {"443", "8080", "80", "3000"}, 2},
    {"What does JSON stand for?",
     {"JavaScript Object Notation", "Java Standard Object Notation",
      "JavaScript Online Notation", "Java Source Open Network"}, 0},
    {"Which sorting algorithm has the best average time complexity?",
     {"Bubble Sort O(n^2)", "Merge Sort O(n log n)",
      "Selection Sort O(n^2)", "Insertion Sort O(n^2)"}, 1},
    {"What is '127.0.0.1' known as?",
     {"Gateway", "Broadcast", "Localhost", "DNS Server"}, 2},
    {"What does OOP stand for?",
     {"Object Oriented Programming", "Open Office Protocol",
      "Operational Object Process", "Ordered Object Programming"}, 0},
    {"Which HTTP status code means 'Not Found'?",
     {"500", "403", "404", "301"}, 2},
    {"What is the size of 'int' in most 64-bit C++ compilers?",
     {"2 bytes", "4 bytes", "8 bytes", "Depends on compiler"}, 1},
    {"What does DNS stand for?",
     {"Domain Name System", "Digital Network Service",
      "Data Name Server", "Domain Network System"}, 0},
    {"Which of these is a NoSQL database?",
     {"MySQL", "PostgreSQL", "MongoDB", "Oracle"}, 2},
    {"What is the result of 0.1 + 0.2 == 0.3 in most languages?",
     {"true", "false", "Error", "undefined"}, 1},
};
