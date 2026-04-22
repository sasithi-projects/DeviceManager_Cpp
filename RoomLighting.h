#ifndef ROOMLIGHTING_H
#define ROOMLIGHTING_H

#include "Device.h"
#include <string>

class RoomLighting : public Device
{
private:
    int brightness;   

public:
    RoomLighting(const std::string& ID,
        const std::string& name,
        const std::string& manufacturer,
        int brightness);

   
    void SetBrightness(int brightness);

   
    int GetBrightness() const;

   
    void InteractionEvent() override;
    void ViewInfo() const override;

    void ApplyLightingBrightness(int value) override;
    DeviceCategory GetCategory() const override;
};

#endif
