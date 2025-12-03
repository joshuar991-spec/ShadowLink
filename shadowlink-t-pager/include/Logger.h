#pragma once
#include "ShadowLink.h"
#include <iostream>

namespace shadowlink {
    class Logger : public ILogger {
    public:
        void log(const std::string& msg) override {
            std::cout << msg << std::endl;
        }
    };
}
