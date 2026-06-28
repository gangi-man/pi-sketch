#include "button.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"


void Button::initialize()
{
    gpio_init(m_port);
    gpio_set_dir(m_port, GPIO_IN);
    gpio_pull_up(m_port);

    m_holdStartTime = 0;
}

bool Button::update()
{
    if (m_holdStartTime == 0) {
        if (!gpio_get(m_port))
            m_holdStartTime = time_us_64();
        return false;
    }
        
    if (!gpio_get(m_port)) 
        return false;

    uint64_t timeDelta = time_us_64() - m_holdStartTime;
    m_holdStartTime = 0;

    if (timeDelta < ThresholdTimeUS)
        return false;
    
    return true;
}
