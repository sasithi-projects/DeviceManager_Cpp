#ifndef DEVICE_H
#define DEVICE_H

#include <string>

enum class DeviceCategory
{
    RoomLighting = 1,
    SecurityCamera,
    AirConditioner,
    Projector,
    DoorLock
};

// Abstract base class representing a generic smart campus device.
// Encapsulates shared identity, activation state, and connection state.
// Provides a polymorphic interface for device-specific behaviour.
class Device
{
private:
    std::string deviceID;
    std::string deviceName;
    std::string manufacturer;

    bool status;            // Active / Inactive
    bool connectionStatus;  // Connected / Disconnected

public:
    Device(const std::string& ID, const std::string& name, const std::string& manufacturer);
    virtual ~Device();
    virtual DeviceCategory GetCategory() const = 0;

    // Status control
    void Activate();
    void Deactivate();
    bool IsActive() const;

    // Connection control
    bool CheckConnection() const;
    void SetConnectionStatus(bool connected);

    // getters
    std::string GetID() const;
    std::string GetName() const;

    //interaction validation
    bool CanInteract() const;

    // Polymorphic interface
    virtual void ViewInfo() const;
    virtual void InteractionEvent() = 0;  // Pure virtual function implemented by derived classes
    virtual void ApplyLightingBrightness(int value) {}
    virtual void ApplyTemperature(int value) {}
    virtual void ViewCameraStream() {}
    virtual void ApplyProjectorBrightness(int value) {}
    virtual void ApplyDoorLockState(bool locked, const std::string& user) {}

    // Editable attributes
    void SetName(const std::string& name);
    void SetManufacturer(const std::string& manufacturerName);
};

#endif
