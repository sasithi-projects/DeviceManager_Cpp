#include "RoomLighting.h"
#include "Utility.h"
#include <iostream>

using namespace std;

RoomLighting::RoomLighting(const string& ID,
    const string& name,
    const string& manufacturer,
    int brightness)
    : Device(ID, name, manufacturer),
    brightness(brightness)
{
}

void RoomLighting::SetBrightness(int value)
{
    brightness = value;
}


int RoomLighting::GetBrightness() const
{
    return brightness;
}


void RoomLighting::InteractionEvent()
{
    if (!CanInteract())
        return;

    cout << "\n--- ROOM LIGHTING ---\n";
    cout << "Current brightness: " << GetBrightness() << endl;

    cout << "Enter new brightness (0-100): ";
    int newBrightness = ValidateInput(0, 100);

    SetBrightness(newBrightness);

    cout << "Brightness updated to "
        << GetBrightness() << endl;
}


void RoomLighting::ViewInfo() const
{
    Device::ViewInfo();
    cout << "Brightness Level : "
        << GetBrightness() << endl;
}

// Applies brightness change during system-wide operations
void RoomLighting::ApplyLightingBrightness(int value)
{
    if (IsActive() && CheckConnection())
    {
        SetBrightness(value);
        cout << GetName()
            << " brightness updated to "
            << value << endl;
    }
}
DeviceCategory RoomLighting::GetCategory() const
{
    return DeviceCategory::RoomLighting;
}
