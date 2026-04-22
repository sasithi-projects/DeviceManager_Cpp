#include "DoorLock.h"
#include "Utility.h"
#include <iostream>

using namespace std;

DoorLock::DoorLock(const string& ID,
    const string& name,
    const string& manufacturer,
    bool locked,
    const string& lastUser)
    : Device(ID, name, manufacturer),
    locked(locked),
    lastChangedBy(lastUser)
{
}

void DoorLock::SetLocked(bool value)
{
    locked = value;
}

void DoorLock::SetLastChangedBy(const string& user)
{
    lastChangedBy = user;
}

bool DoorLock::IsLocked() const
{
    return locked;
}

string DoorLock::GetLastChangedBy() const
{
    return lastChangedBy;
}

void DoorLock::InteractionEvent()
{
    if (!CanInteract())
        return;
    int choice;

    do
    {
        cout << "\n--- DOOR LOCK ---\n";
        cout << "Current status: ";

        if (locked)
        {
            cout << "LOCKED" << endl;
            cout << "1. Unlock door\n";
        }
        else
        {
            cout << "UNLOCKED" << endl;
            cout << "1. Lock door\n";
        }

        cout << "0. Back\n";
        cout << "Choice: ";

        choice = ValidateInput(0, 1);

        if (choice == 1)
        {
            cin.ignore();
            string user = ValidateNonEmptyString("Enter your name: ");

            locked = !locked;
            lastChangedBy = user;

            if (locked)
            {
                cout << "Door locked by " << user << endl;
            }
            else
            {
                cout << "Door unlocked by " << user << endl;
            }
        }

    } while (choice != 0);
}

// Displays door lock-specific state in addition to base device information.
void DoorLock::ViewInfo() const
{
    Device::ViewInfo();

    cout << "Lock Status     : ";
    if (locked)
    {
        cout << "Locked" << endl;
    }
    else
    {
        cout << "Unlocked" << endl;
    }

    cout << "Last Changed By : " << lastChangedBy << endl;
}

// Applies lock/unlock state during system-wide operations.
void DoorLock::ApplyDoorLockState(bool locked,
    const std::string& user)
{
    if (IsActive() && CheckConnection())
    {
        SetLocked(locked);
        cout << GetName()
            << (locked ? " locked by " : " unlocked by ")
            << user << endl;
    }
}
DeviceCategory DoorLock::GetCategory() const
{
    return DeviceCategory::DoorLock;
}