#ifndef DOORLOCK_H
#define DOORLOCK_H

#include "Device.h"
#include <string>

class DoorLock : public Device
{
private:
    bool locked;
    std::string lastChangedBy;

public:
    DoorLock(const std::string& ID,
        const std::string& name,
        const std::string& manufacturer,
        bool locked,
        const std::string& lastUser);

    void SetLocked(bool locked);
    void SetLastChangedBy(const std::string& user);

    bool IsLocked() const;
    std::string GetLastChangedBy() const;

    void InteractionEvent() override;
    void ViewInfo() const override;

    void ApplyDoorLockState(bool locked,
        const std::string& user) override;
    DeviceCategory GetCategory() const override;
};

#endif
