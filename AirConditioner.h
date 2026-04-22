#ifndef AIRCONDITIONER_H
#define AIRCONDITIONER_H

#include "Device.h"
#include <string>

class AirConditioner : public Device
{
private:
    int targetTemperature;

public:
    AirConditioner(const std::string& ID,
        const std::string& name,
        const std::string& manufacturer,
        int temperature);


    void SetTargetTemperature(int temperature);


    int GetTargetTemperature() const;

    void InteractionEvent() override;
    void ViewInfo() const override;

    void ApplyTemperature(int value) override;
    DeviceCategory GetCategory() const override;
};

#endif
