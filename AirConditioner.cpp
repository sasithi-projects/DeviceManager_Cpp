#include "AirConditioner.h"
#include "Utility.h"
#include <iostream>

using namespace std;

AirConditioner::AirConditioner(const string& ID,
    const string& name,
    const string& manufacturer,
    int temperature)
    : Device(ID, name, manufacturer),
    targetTemperature(temperature)
{
}

void AirConditioner::SetTargetTemperature(int temperature)
{
    targetTemperature = temperature;
}

int AirConditioner::GetTargetTemperature() const
{
    return targetTemperature;
}

// Handles user-driven temperature adjustment.
void AirConditioner::InteractionEvent()
{

    if (!CanInteract())
        return;

    cout << "\n--- AIR CONDITIONER ---\n";
    cout << "Current temperature: "
        << targetTemperature << " degrees." << endl;

    cout << "Enter new temperature (16-30): ";
    int newTemp = ValidateInput(16, 30);

    targetTemperature = newTemp;

    cout << "Temperature updated to "
        << targetTemperature << " degrees." << endl;
}

// Displays air conditioner-specific details in addition to base device information.
void AirConditioner::ViewInfo() const
{
    Device::ViewInfo();
    cout << "Temperature: "
        << targetTemperature << " degrees" << endl;
}

// Applies temperature change during system-wide operations.
void AirConditioner::ApplyTemperature(int value)
{
    if (IsActive() && CheckConnection())
    {
        SetTargetTemperature(value);
        cout << GetName()
            << " temperature updated to "
            << value << endl;
    }
}
DeviceCategory AirConditioner::GetCategory() const
{
    return DeviceCategory::AirConditioner;
}