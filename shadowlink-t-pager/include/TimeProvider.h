#pragma once
#include "ShadowLink.h"

namespace shadowlink {
    class TimeProvider : public ITimeProvider {
    public:
        TimeProvider() = default;
        ms_t now_ms() const override;
    };
}
