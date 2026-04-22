#ifndef SECURITYCAMERA_H
#define SECURITYCAMERA_H

#include "Device.h"
#include <string>

// Enums for fixed choices
enum class CameraQuality
{
    Q720,
    Q1080,
    Q4K
};

enum class PowerType
{
    Mains = 1,
    Battery,
    BatterySolar
};

class SecurityCamera : public Device
{
private:
    CameraQuality cameraQuality;
    PowerType powerType;

public:
    SecurityCamera(const std::string& ID,
        const std::string& name,
        const std::string& manufacturer,
        CameraQuality quality,
        PowerType power);

    void SetCameraQuality(CameraQuality quality);
    void SetPowerType(PowerType power);

    void InteractionEvent() override;
    void ViewInfo() const override;
    
    void ViewCameraStream() override;
    DeviceCategory GetCategory() const override;
};

#endif
