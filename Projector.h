#ifndef PROJECTOR_H
#define PROJECTOR_H

#include "Device.h"
#include <string>

enum class InputSource
{
    VGA,
    HDMI,
    Wireless
};

class Projector : public Device
{
private:
    InputSource inputSource;
    int brightness;  

public:
    Projector(const std::string& ID,
        const std::string& name,
        const std::string& manufacturer,
        InputSource source,
        int brightness);


    void SetInputSource(InputSource source);
    void SetBrightness(int brightness);

    InputSource GetInputSource() const;
    int GetBrightness() const;

    void InteractionEvent() override;
    void ViewInfo() const override;

    void ApplyProjectorBrightness(int value) override;
    DeviceCategory GetCategory() const override;
};

#endif
