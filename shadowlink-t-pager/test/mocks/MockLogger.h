#pragma once
#include "ShadowLink.h"
#include <string>
#include <vector>

namespace shadowlink {

class MockLogger : public ILogger {
public:
    MockLogger() = default;
    void log(const std::string& msg) override { last_messages.push_back(msg); }
    const std::vector<std::string>& messages() const { return last_messages; }
    void clear() { last_messages.clear(); }
private:
    std::vector<std::string> last_messages;
};

} // namespace shadowlink
