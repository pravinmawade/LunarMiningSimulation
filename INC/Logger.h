#include <iostream>
#include <mutex>
#include <string>
#include <sstream>

#pragma once

using namespace std;

class Logger {
    
    mutex logMtx;

    Logger(){};
    ~Logger(){};

public:

    static Logger& Log() {
        static Logger instance;
        return instance;
    }
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;


    void log(const string &str)
    {
        {
            lock_guard<mutex> lock(logMtx);
            cout << str << endl;
        }
    }
    void log(ostringstream &oss)
    {
        {
            lock_guard<mutex> lock(logMtx);
            cout << oss.str() << endl;
            oss.str("");
            oss.clear();
        }
    }
};
