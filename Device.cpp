#include "Device.h"
#include <iostream>

using namespace std;

Device::Device(const std::string& ID, const string& name, const string& manufacturer)
    : deviceID(ID),
    deviceName(name),
    manufacturer(manufacturer),
    status(false),          // All devices inactive by default
    connectionStatus(true)  // Default connected (as per brief)
{
}

Device::~Device()
{
}

// Prevent activation if device is disconnected
void Device::Activate()
{
    if (!connectionStatus)
    {
        cout << "Cannot activate " << deviceName
            << ". Device is disconnected.\n";
        return;
    }

    if (status)
    {
        cout << deviceName << " is already active.\n";
        return;
    }

    status = true;
    cout << deviceName << " activated.\n";
}

void Device::Deactivate()
{
    if (!status)
    {
        cout << deviceName << " is already inactive.\n";
        return;
    }

    status = false;
    cout << deviceName << " deactivated.\n";
}

bool Device::CheckConnection() const
{
    return connectionStatus;
}

void Device::SetConnectionStatus(bool connected)
{
    connectionStatus = connected;

    if (!connectionStatus)
    {
        cout << deviceName << " is now disconnected.\n";
    }
    else
    {
        cout << deviceName << " is now connected.\n";
    }
}

bool Device::IsActive() const
{
    return status;
}

bool Device::CanInteract() const
{
    if (!connectionStatus)
    {
        cout << "Device is disconnected. Cannot process interaction.\n";
        return false;
    }

    if (!status)
    {
        cout << "Device is inactive. Activate it first.\n";
        return false;
    }

    return true;
}

std::string Device::GetID() const
{
    return deviceID;
}

string Device::GetName() const
{
    return deviceName;
}

void Device::ViewInfo() const
{
    cout << "ID           : " << deviceID << "\n";
    cout << "Name         : " << deviceName << "\n";
    cout << "Manufacturer : " << manufacturer << "\n";

    cout << "Status       : ";
    if (status)
        cout << "Active\n";
    else
        cout << "Inactive\n";

    cout << "Connection   : ";
    if (connectionStatus)
        cout << "Connected\n";
    else
        cout << "Disconnected\n";
}


void Device::SetName(const string& name)
{
    deviceName = name;
}

void Device::SetManufacturer(const string& manufacturerName)
{
    manufacturer = manufacturerName;
}
