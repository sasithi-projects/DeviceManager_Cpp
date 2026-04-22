#include "Projector.h"
#include "Utility.h"
#include <iostream>

using namespace std;

Projector::Projector(const string& ID,
    const string& name,
    const string& manufacturer,
    InputSource source,
    int brightness)
    : Device(ID, name, manufacturer),
    inputSource(source),
    brightness(brightness)
{
}

void Projector::SetInputSource(InputSource source)
{
    inputSource = source;
}

void Projector::SetBrightness(int value)
{
    brightness = value;
}

InputSource Projector::GetInputSource() const
{
    return inputSource;
}

int Projector::GetBrightness() const
{
    return brightness;
}

// Provides an interactive menu for adjusting projector settings.
void Projector::InteractionEvent()
{
    if (!CanInteract())
        return;

        int choice;

        do// Loop until user selects exit option
        {
            cout << "\n--- PROJECTOR ---\n";
            cout << "1. Change input source\n";
            cout << "2. Change brightness\n";
            cout << "0. Back\n";
            cout << "Choice: ";

            choice = ValidateInput(0, 2);

            if (choice == 1)
            {
                cout << "Select input source:\n";
                cout << "1. VGA\n";
                cout << "2. HDMI\n";
                cout << "3. Wireless\n";
                cout << "Choice: ";

                int src = ValidateInput(1, 3);

                if (src == 1)
                    inputSource = InputSource::VGA;
                else if (src == 2)
                    inputSource = InputSource::HDMI;
                else
                    inputSource = InputSource::Wireless;

                cout << "Input source updated.\n";
            }
            else if (choice == 2)
            {
                cout << "Current brightness: " << brightness << endl;
                cout << "Enter new brightness (0-100): ";

                int newBrightness = ValidateInput(0, 100);
                brightness = newBrightness;

                cout << "Brightness updated to " << brightness << endl;
            }

        } while (choice != 0);
    

}

// Displays projector-specific configuration in addition to base device details.
void Projector::ViewInfo() const
{
    Device::ViewInfo();

    cout << "Input Source     : ";
    switch (inputSource)
    {
    case InputSource::VGA:
        cout << "VGA";
        break;
    case InputSource::HDMI:
        cout << "HDMI";
        break;
    case InputSource::Wireless:
        cout << "Wireless";
        break;
    }
    cout << endl;

    cout << "Brightness Level : " << brightness << endl;
}

// Applies brightness adjustment during system-wide control operations.
void Projector::ApplyProjectorBrightness(int value)
{
    if (IsActive() && CheckConnection())
    {
        SetBrightness(value);
        cout << GetName()
            << " brightness updated to "
            << value << endl;
    }
}
DeviceCategory Projector::GetCategory() const
{
    return DeviceCategory::Projector;
}