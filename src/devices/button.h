#pragma once
#include <stdint.h>


class Button {
    static const int64_t ThresholdTimeUS = 20 * 1000;
        
    uint8_t m_port;
    uint64_t m_holdStartTime;
    
public:
    Button(uint8_t port) : m_port(port) {}

    void initialize();
    bool update();
};
