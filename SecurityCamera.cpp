#include "SecurityCamera.h"
#include <iostream>

using namespace std;


SecurityCamera::SecurityCamera(const string& ID,
    const string& name,
    const string& manufacturer,
    CameraQuality quality,
    PowerType power)
    : Device(ID, name, manufacturer),
    cameraQuality(quality),
    powerType(power)
{
}


void SecurityCamera::SetCameraQuality(CameraQuality quality)
{
    cameraQuality = quality;
}

void SecurityCamera::SetPowerType(PowerType power)
{
    powerType = power;
}

// Overrides base interaction to simulate viewing the camera feed.
void SecurityCamera::InteractionEvent()
{
    if (!CanInteract())
        return;

    cout << "Now viewing camera: "
        << GetName() << endl;
}

// Displays camera-specific details in addition to base device information.
void SecurityCamera::ViewInfo() const
{
    Device::ViewInfo();

    cout << "Camera Quality : ";
    switch (cameraQuality)
    {
    case CameraQuality::Q720:
        cout << "720p";
        break;
    case CameraQuality::Q1080:
        cout << "1080p";
        break;
    case CameraQuality::Q4K:
        cout << "4K";
        break;
    }
    cout << endl;

    cout << "Power Type     : ";
    switch (powerType)
    {
    case PowerType::Mains:
        cout << "Mains Powered";
        break;
    case PowerType::Battery:
        cout << "Battery Powered";
        break;
    case PowerType::BatterySolar:
        cout << "Battery + Solar";
        break;
    }
    cout << endl;
}

// Allows camera stream to be triggered during system-wide operations.
void SecurityCamera::ViewCameraStream()
{
    if (IsActive() && CheckConnection())
    {
        cout << "Viewing camera: "
            << GetName() << endl;
    }
}

DeviceCategory SecurityCamera::GetCategory() const
{
    return DeviceCategory::SecurityCamera;
}