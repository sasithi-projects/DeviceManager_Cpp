// SystemManager coordinates all device operations.
// Owns Device objects via unique_ptr, forming a composition relationship.
// Responsible for menu navigation, device lifecycle management,
// and system-wide control operations.

#include "SystemManager.h"
#include "RoomLighting.h"
#include "SecurityCamera.h"
#include "AirConditioner.h"
#include "Projector.h"
#include "DoorLock.h"

#include <iostream>
#include <iomanip>

using namespace std;


const int UI_WIDTH = 80;


int ValidateInput(int min, int max)
{
    int value;
    char extra;

    while (true)
    {
        if (cin >> value)
        {
            // Check if there is anything else left on the line
            if (cin.peek() == '\n' && value >= min && value <= max)
            {
                cin.get(); // consume newline
                return value;
            }
        }

        cout << "Invalid input. Enter a value between "
            << min << " and " << max << ": ";

        cin.clear();
        while (cin.get() != '\n');
    }
}

string ToUpperCase(string text)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = text[i] - ('a' - 'A');
        }
    }
    return text;
}


string ValidateNonEmptyString(const string& prompt)
{
    string input;
    bool onlySpaces;

    do
    {
        cout << prompt;
        getline(cin, input);

        onlySpaces = true;

        for (size_t i = 0; i < input.length(); i++)
        {
            if (input[i] != ' ')
            {
                onlySpaces = false;
                break;
            }
        }

        if (input.empty() || onlySpaces)
        {
            cout << "Input cannot be empty. Please try again.\n";
        }

    } while (input.empty() || onlySpaces);

    return input;
}

void SystemManager::Run()
{
    InitialiseSampleDevices();

    int choice;
    do
    {
        ShowMainMenu();

        choice = ValidateInput(0, 6);

        switch (choice)
        {
        case 1:
            HandleViewAndSelectDevice();
            break;

        case 2:
            HandleAddDevice();
            break;

        case 3:
            HandleRemoveDevice();
            break;

        case 4:
            ListDevicesByConnection();
            break;

        case 5:
            HandleSearchDevice();
            break;

        case 6:
            ManageAllDevices();
            break;

        case 0:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid option.\n";
        }

    } while (choice != 0);
}

void SystemManager::ToggleConnectionStatus(Device* device)
{
    PrintTitle("CONNECTION STATUS");

    cout << "Device: " << device->GetName() << "\n\n";

    cout << "Current status: "
        << (device->CheckConnection() ? "Connected" : "Disconnected")
        << "\n\n";

    cout << "1. Connect\n";
    cout << "0. Disconnect\n";

    PrintBorder();
    cout << "Choose option: ";

    int choice = ValidateInput(0, 1);

    device->SetConnectionStatus(choice == 1);
}

// Generates a unique device ID based on device category.
// Uses category-specific prefixes and internal counters.
string SystemManager::GenerateID(DeviceCategory category)
{
    string prefix;
    int number = 0;

    switch (category)
    {
    case DeviceCategory::RoomLighting:
        prefix = "RL";
        number = rlCounter++;
        break;

    case DeviceCategory::AirConditioner:
        prefix = "AC";
        number = acCounter++;
        break;

    case DeviceCategory::SecurityCamera:
        prefix = "SC";
        number = scCounter++;
        break;

    case DeviceCategory::Projector:
        prefix = "PJ";
        number = pjCounter++;
        break;

    case DeviceCategory::DoorLock:
        prefix = "DL";
        number = dlCounter++;
        break;
    }

    if (number < 10)
        return prefix + "00" + to_string(number);
    else if (number < 100)
        return prefix + "0" + to_string(number);
    else
        return prefix + to_string(number);
}

bool SystemManager::IsIDUnique(const string& id) const
{
    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i]->GetID() == id)
            return false;
    }
    return true;
}

void SystemManager::InitialiseSampleDevices()
{
    AddDevice(make_unique<RoomLighting>(
        GenerateID(DeviceCategory::RoomLighting),
        "Lecture Hall Light",
        "Philips",
        50));

    AddDevice(make_unique<SecurityCamera>(
        GenerateID(DeviceCategory::SecurityCamera),
        "Entrance Camera",
        "Hikvision",
        CameraQuality::Q1080,
        PowerType::Mains
    ));

    AddDevice(make_unique<AirConditioner>(
        GenerateID(DeviceCategory::AirConditioner),
        "Lab AC",
        "LG",
        22));

    AddDevice(make_unique<Projector>(
        GenerateID(DeviceCategory::Projector),
        "Seminar Projector",
        "Epson",
        InputSource::HDMI,
        70));

    AddDevice(make_unique<DoorLock>(
        GenerateID(DeviceCategory::DoorLock),
        "Server Room Door",
        "Yale",
        true,
        "System"
    ));
}

// Transfers ownership of a dynamically created Device into the system.
void SystemManager::AddDevice(unique_ptr<Device> device)
{
    devices.push_back(move(device));

}

void SystemManager::ShowMainMenu() const
{
    PrintTitle("MAIN MENU");

    cout << "1. View & Select Device\n";
    cout << "2. Add New Device\n";
    cout << "3. Remove Device\n";
    cout << "4. View Connection Status\n";
    cout << "5. Search Device\n";
    cout << "6. Manage All Devices\n";
    cout << "0. Exit\n";

    PrintBorder();
    cout << "Enter choice: ";
}

void SystemManager::ShowManageAllDevicesMenu() const
{
    PrintTitle("MANAGE ALL DEVICES");

    cout << "1. Activate all devices\n";
    cout << "2. Deactivate all devices\n";
    cout << "3. Interact with all devices\n";
    cout << "4. View all device details\n";
    cout << "0. Back\n";

    PrintBorder();
    cout << "Choose option: ";
}

void SystemManager::ShowDeviceMenu() const
{
    PrintTitle("DEVICE MENU");

    cout << "1. Activate\n";
    cout << "2. Deactivate\n";
    cout << "3. Interact\n";
    cout << "4. View info\n";
    cout << "5. Edit details\n";
    cout << "6. Change connection status\n";
    cout << "0. Back\n";

    PrintBorder();
    cout << "Choose action: ";
}

void SystemManager::ShowAddDeviceMenu() const
{
    PrintTitle("ADD NEW DEVICE");

    cout << "1. Room Lighting\n";
    cout << "2. Security Camera\n";
    cout << "3. Air Conditioner\n";
    cout << "4. Projector\n";
    cout << "5. Door Lock\n";
    cout << "0. Cancel\n";

    PrintBorder();
    cout << "Select device type: ";
}
void SystemManager::ShowControlByTypeMenu() const
{
    PrintTitle("CONTROL BY DEVICE TYPE");

    cout << "1. Room Lighting\n";
    cout << "2. Air Conditioners\n";
    cout << "3. Security Cameras\n";
    cout << "4. Projectors\n";
    cout << "5. Door Locks\n";
    cout << "0. Back\n";

    PrintBorder();
    cout << "Choose option: ";
}

void SystemManager::HandleViewAndSelectDevice()
{
    if (devices.empty())
    {
        PrintTitle("VIEW DEVICE");
        cout << "No devices available.\n";
        PrintBorder();
        return;
    }

    ListAllDevices();

    std::string id;
    Device* device = nullptr;

    do
    {
        cout << "Enter device ID (or 0 to cancel): ";
        std::getline(std::cin, id);

        id = ToUpperCase(id);

        if (id == "0")
            return;

        device = GetDeviceByID(id);

        if (!device)
        {
            cout << "Invalid device ID. Please try again.\n\n";
        }

    } while (!device);

    DeviceMenu(device);
}

void SystemManager::DeviceMenu(Device* device)
{
    int action;

    do
    {
        PrintTitle("DEVICE MENU");

        cout << "Device: " << device->GetName() << "\n\n";

        cout << "1. Activate\n";
        cout << "2. Deactivate\n";
        cout << "3. Interact\n";
        cout << "4. View info\n";
        cout << "5. Edit details\n";
        cout << "6. Change connection status\n";

        PrintBorder();
        cout << "Choose action (0 to go back): ";

        action = ValidateInput(0, 6);

        switch (action)
        {
        case 1:
            device->Activate();
            break;

        case 2:
            device->Deactivate();
            break;

        case 3:
            device->InteractionEvent();
            break;

        case 4:
            PrintTitle("DEVICE INFO");
            device->ViewInfo();
            PrintBorder();
            break;

        case 5:
            EditDevice(device);
            break;

        case 6:
            ToggleConnectionStatus(device);
            break;
        }

    } while (action != 0);
}

void SystemManager::HandleAddDevice()
{
    ShowAddDeviceMenu();

    int type = ValidateInput(0, 5);

    if (type == 0)
        return;


    PrintTitle("ENTER DEVICE DETAILS");

    string name = ValidateNonEmptyString("Enter device name: ");
    string manufacturer = ValidateNonEmptyString("Enter manufacturer: ");

    string id;
    unique_ptr<Device> newDevice = nullptr;


    switch (type)
    {
    case 1: // Room Lighting
    {
        id = GenerateID(DeviceCategory::RoomLighting);
        cout << "Assigned ID: " << id << "\n";

        cout << "Enter brightness (0-100): ";
        int brightness = ValidateInput(0, 100);

        newDevice = make_unique<RoomLighting>(
            id, name, manufacturer, brightness);
        break;
    }

    case 2: // Security Camera
    {
        id = GenerateID(DeviceCategory::SecurityCamera);
        cout << "Assigned ID: " << id << "\n";

        cout << "Camera quality:\n"
            << "1. 720p\n"
            << "2. 1080p\n"
            << "3. 4K\n"
            << "Enter choice: ";

        int q = ValidateInput(1, 3);

        cout << "Power type:\n"
            << "1. Mains\n"
            << "2. Battery\n"
            << "3. Battery + Solar\n"
            << "Enter choice: ";

        int p = ValidateInput(1, 3);

        CameraQuality quality = CameraQuality::Q720;
        if (q == 2) quality = CameraQuality::Q1080;
        else if (q == 3) quality = CameraQuality::Q4K;

        PowerType power = PowerType::Mains;
        if (p == 2) power = PowerType::Battery;
        else if (p == 3) power = PowerType::BatterySolar;

        newDevice = make_unique<SecurityCamera>(
            id, name, manufacturer, quality, power);

        break;
    }

    case 3: // Air Conditioner
    {
        id = GenerateID(DeviceCategory::AirConditioner);
        cout << "Assigned ID: " << id << "\n";

        cout << "Enter target temperature (16-30): ";
        int temperature = ValidateInput(16, 30);

        newDevice = make_unique<AirConditioner>(
            id, name, manufacturer, temperature);
        break;
    }

    case 4: // Projector
    {
        id = GenerateID(DeviceCategory::Projector);
        cout << "Assigned ID: " << id << "\n";

        cout << "Input source:\n"
            << "1. VGA\n"
            << "2. HDMI\n"
            << "3. Wireless\n"
            << "Enter choice: ";

        int src = ValidateInput(1, 3);

        cout << "Enter brightness (0-100): ";
        int brightness = ValidateInput(0, 100);

        InputSource source = InputSource::VGA;
        if (src == 2) source = InputSource::HDMI;
        else if (src == 3) source = InputSource::Wireless;

        newDevice = make_unique<Projector>(
            id, name, manufacturer, source, brightness);
        break;

    }

    case 5: // Door Lock
    {
        id = GenerateID(DeviceCategory::DoorLock);
        cout << "Assigned ID: " << id << "\n";

        string user =
            ValidateNonEmptyString("Enter your name: ");

        newDevice = make_unique<DoorLock>(
            id, name, manufacturer, true, user);
        break;
    }
    }
    devices.push_back(move(newDevice));

    PrintBorder();
    cout << "Device added successfully.\n";
    PrintBorder();

}

void SystemManager::HandleRemoveDevice()
{
    ListAllDevices();

    string id;

    while (true)
    {
        PrintBorder();
        cout << "Enter device ID to remove (0 to cancel): ";

        cin >> id;

        if (id == "0")
        {
            cout << "Returning to main menu...\n";
            return;
        }

        id = ToUpperCase(id);

        Device* device = GetDeviceByID(id);

        if (!device)
        {
            cout << "Device not found. Please try again.\n";
            continue;
        }

        char confirm;

        while (true)
        {
            PrintBorder();
            cout << "Are you sure you want to delete " << id
                << " - " << device->GetName()
                << "? (Y/N): ";

            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                RemoveDeviceByID(id);

                PrintBorder();
                cout << "Device removed successfully.\n";
                PrintBorder();

                if (devices.empty())
                {
                    cout << "No more devices left.\n";
                    return;
                }

                ListAllDevices();
                break;
            }
            else if (confirm == 'N' || confirm == 'n')
            {
                cout << "Deletion cancelled.\n";
                break;
            }
            else
            {
                cout << "Invalid input. Enter Y or N.\n";
            }
        }
    }
}


void SystemManager::HandleSearchDevice()
{
    if (devices.empty())
    {
        PrintBorder();
        cout << "No devices available.\n";
        PrintBorder();
        return;
    }

    PrintTitle("SEARCH DEVICE");

    string id;

    while (true)
    {
        PrintBorder();
        cout << "Enter device ID to search (0 to cancel): ";

        cin >> id;

        if (id == "0")
        {
            cout << "Returning to main menu...\n";
            return;
        }

        id = ToUpperCase(id);

        Device* device = GetDeviceByID(id);

        if (!device)
        {
            cout << "Device not found. Please try again.\n";
            continue;
        }

        PrintBorder();
        cout << "Device found: "
            << device->GetID()
            << " | "
            << device->GetName()
            << "\n";
        PrintBorder();

        DeviceMenu(device);
    }
}
void SystemManager::ManageAllDevices()
{
    if (devices.empty())
    {
        PrintTitle("MANAGE ALL DEVICES");
        cout << "No devices available.\n";
        PrintBorder();
        return;
    }

    int option;

    do
    {
        ShowManageAllDevicesMenu();

        option = ValidateInput(0, 4);

        switch (option)
        {
        case 1:
            ActivateAllDevices();
            break;

        case 2:
            DeactivateAllDevices();
            break;

        case 3:
            ControlDevicesByType();
            break;

        case 4:
            ViewAllDevices();
            break;
        }

    } while (option != 0);
}

void SystemManager::ControlDevicesByType()
{
    int option;

    do
    {
        ShowControlByTypeMenu();
        option = ValidateInput(0, 5);

        if (option == 0)
            break;

        DeviceCategory category = GetCategoryFromOption(option);

        if (!ListActiveDevicesByCategory(category))
            continue;

        ApplyActionToCategory(category);

    } while (option != 0);
}

void SystemManager::EditDevice(Device* device)
{
    int choice;

    do
    {
        PrintTitle("EDIT DEVICE DETAILS");

        cout << "Device: " << device->GetName() << "\n\n";

        cout << "1. Change device name\n";
        cout << "2. Change manufacturer\n";

        PrintBorder();
        cout << "Select option (0 to go back): ";

        choice = ValidateInput(0, 2);

        if (choice == 1)
        {
            string newName =
                ValidateNonEmptyString("Enter new device name: ");

            device->SetName(newName);
            cout << "Device name updated.\n";
        }
        else if (choice == 2)
        {
            string newManufacturer =
                ValidateNonEmptyString("Enter new manufacturer: ");

            device->SetManufacturer(newManufacturer);
            cout << "Manufacturer updated.\n";
        }

    } while (choice != 0);
}

void SystemManager::ListAllDevices() const
{
    if (devices.empty())
    {
        PrintTitle("DEVICE LIST");
        cout << "No devices available.\n";
        PrintBorder();
        return;
    }

    PrintTitle("DEVICE LIST");

    cout << std::left
        << std::setw(10) << "ID"
        << " | "
        << std::setw(UI_WIDTH - 15) << "Device Name"
        << endl;

    PrintBorder();

    for (size_t i = 0; i < devices.size(); i++)
    {
        cout << std::left
            << std::setw(10) << devices[i]->GetID()
            << " | "
            << std::setw(UI_WIDTH - 15) << devices[i]->GetName()
            << endl;
    }

    PrintBorder();
}

void SystemManager::ListDevicesByConnection() const
{
    PrintTitle("DEVICE CONNECTION STATUS");

    bool foundConnected = false;

    cout << "CONNECTED DEVICES\n";
    PrintBorder();

    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i]->CheckConnection())
        {
            cout << devices[i]->GetID()
                << " | "
                << devices[i]->GetName() << "\n";
            foundConnected = true;
        }
    }

    if (!foundConnected)
        cout << "No connected devices.\n";

    cout << "\n";

    bool foundDisconnected = false;

    cout << "DISCONNECTED DEVICES\n";
    PrintBorder();

    for (size_t i = 0; i < devices.size(); i++)
    {
        if (!devices[i]->CheckConnection())
        {
            cout << devices[i]->GetID()
                << " | "
                << devices[i]->GetName() << "\n";
            foundDisconnected = true;
        }
    }

    if (!foundDisconnected)
        cout << "No disconnected devices.\n";

    PrintBorder();
}

Device* SystemManager::GetDeviceByID(const string& id)
{
    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i]->GetID() == id)
            return devices[i].get();
    }
    return nullptr;
}

bool SystemManager::RemoveDeviceByID(const string& id)

{
    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i]->GetID() == id)
        {
            devices.erase(devices.begin() + i);
            return true;
        }
    }
    return false;
}

void SystemManager::ActivateAllDevices()
{
    for (size_t i = 0; i < devices.size(); i++)
    {
        devices[i]->Activate();
    }
}
void SystemManager::DeactivateAllDevices()
{
    for (size_t i = 0; i < devices.size(); i++)
    {
        devices[i]->Deactivate();
    }
}
void SystemManager::ViewAllDevices() const
{
    for (size_t i = 0; i < devices.size(); i++)
    {
        PrintTitle("DEVICE INFO");
        devices[i]->ViewInfo();
        PrintBorder();
    }
}

// Applies category-specific actions to all matching devices.
DeviceCategory SystemManager::GetCategoryFromOption(int option) const
{
    switch (option)
    {
    case 1: return DeviceCategory::RoomLighting;
    case 2: return DeviceCategory::AirConditioner;
    case 3: return DeviceCategory::SecurityCamera;
    case 4: return DeviceCategory::Projector;
    case 5: return DeviceCategory::DoorLock;
    default: return DeviceCategory::RoomLighting;
    }
}

// Filters devices by category and active/connection state before applying bulk operations.
bool SystemManager::ListActiveDevicesByCategory(DeviceCategory category) const
{
    PrintTitle("AVAILABLE DEVICES");

    bool found = false;

    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i]->GetCategory() == category &&
            devices[i]->IsActive() &&
            devices[i]->CheckConnection())
        {
            cout << devices[i]->GetID()
                << " | "
                << devices[i]->GetName() << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No active or connected devices of this type.\n";

    PrintBorder();

    return found;
}
void SystemManager::ApplyActionToCategory(DeviceCategory category)
{
    switch (category)
    {
    case DeviceCategory::RoomLighting:
    {
        cout << "Enter brightness (0-100): ";
        int value = ValidateInput(0, 100);

        for (size_t i = 0; i < devices.size(); i++)
            if (devices[i]->GetCategory() == category)
                devices[i]->ApplyLightingBrightness(value);
        break;
    }

    case DeviceCategory::AirConditioner:
    {
        cout << "Enter temperature (16-30): ";
        int value = ValidateInput(16, 30);

        for (size_t i = 0; i < devices.size(); i++)
            if (devices[i]->GetCategory() == category)
                devices[i]->ApplyTemperature(value);
        break;
    }

    case DeviceCategory::SecurityCamera:
    {
        for (size_t i = 0; i < devices.size(); i++)
            if (devices[i]->GetCategory() == category)
                devices[i]->ViewCameraStream();
        break;
    }

    case DeviceCategory::Projector:
    {
        cout << "Enter brightness (0-100): ";
        int value = ValidateInput(0, 100);

        for (size_t i = 0; i < devices.size(); i++)
            if (devices[i]->GetCategory() == category)
                devices[i]->ApplyProjectorBrightness(value);
        break;
    }

    case DeviceCategory::DoorLock:
    {
        cout << "1. Lock all\n";
        cout << "2. Unlock all\n";
        cout << "Enter choice: ";

        int lockOption = ValidateInput(1, 2);
        string user = ValidateNonEmptyString("Enter your name: ");

        bool lockState = (lockOption == 1);

        for (size_t i = 0; i < devices.size(); i++)
            if (devices[i]->GetCategory() == category)
                devices[i]->ApplyDoorLockState(lockState, user);
        break;
    }
    }
}

void SystemManager::PrintBorder() const
{
    for (int i = 0; i < UI_WIDTH; i++)
        cout << "-";

    cout << endl;
}

void SystemManager::PrintTitle(const string& title) const
{
    PrintBorder();

    int padding = (UI_WIDTH - title.length()) / 2;

    if (padding < 0)
        padding = 0;

    cout << string(padding, ' ') << title << endl;

    PrintBorder();
}














