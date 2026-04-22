#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include <vector>
#include<memory>
#include "Device.h"
#include <string>

// Manages the lifecycle and control of all devices in the system.
// Owns Device objects via unique_ptr, forming a composition relationship.
class SystemManager
{
public:
	void Run();
	void ToggleConnectionStatus(Device* device);

private:
	int rlCounter = 1;
	int acCounter = 1;
	int scCounter = 1;
	int pjCounter = 1;
	int dlCounter = 1;

    // Collection of dynamically allocated devices.
    // unique_ptr ensures exclusive ownership and automatic memory management.

    std::vector<std::unique_ptr<Device>> devices;

    std::string GenerateID(DeviceCategory category);
    bool IsIDUnique(const std::string& id) const;
    void InitialiseSampleDevices();
    void AddDevice(std::unique_ptr<Device> device);

   
    // Menu Display Functions
    void ShowMainMenu() const;
    void ShowManageAllDevicesMenu() const;
    void ShowDeviceMenu() const;
    void ShowAddDeviceMenu() const;
    void ShowControlByTypeMenu() const;

    // Menu Handlers 
    void HandleViewAndSelectDevice();
    void DeviceMenu(Device* device);
    void HandleAddDevice();
    void HandleRemoveDevice();
    void HandleSearchDevice();
    void ManageAllDevices();
    void ControlDevicesByType();
    void EditDevice(Device* device);


    // Device Listing & Lookup
    void ListAllDevices() const;
    void ListDevicesByConnection() const;
    Device* GetDeviceByID(const std::string& id);
    bool RemoveDeviceByID(const std::string& id);


    // Bulk Operations
    void ActivateAllDevices();
    void DeactivateAllDevices();
    void ViewAllDevices() const;

    // Control Helpers
    DeviceCategory GetCategoryFromOption(int option) const;
    bool ListActiveDevicesByCategory(DeviceCategory category) const;
    void ApplyActionToCategory(DeviceCategory category);

    
    // UI Helpers
    void PrintBorder() const;
    void PrintTitle(const std::string& title) const;
};

#endif	
