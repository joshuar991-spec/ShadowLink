#pragma once
#include "ShadowLink.h"

namespace shadowlink {

class MockTimeProvider : public ITimeProvider {
public:
    MockTimeProvider() : now_value(0) {}
    ms_t now_ms() const override { return now_value; }
    void setNow(ms_t v) { now_value = v; }
private:
    ms_t now_value;
};

} // namespace shadowlink
