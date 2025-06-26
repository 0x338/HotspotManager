#include <windows.h>
#include <iostream>
#include <string>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Networking.NetworkOperators.h>
#include <winrt/Windows.Networking.Connectivity.h>

using namespace winrt;
using namespace Windows::Networking::NetworkOperators;
using namespace Windows::Networking::Connectivity;
using namespace Windows::Foundation;

void StartHotspot(const std::wstring& ssid, const std::wstring& password)
{
    try
    {
        init_apartment();

        auto profile = NetworkInformation::GetInternetConnectionProfile();
        auto tetheringManager = NetworkOperatorTetheringManager::CreateFromConnectionProfile(profile);

        auto tetheringConfig = tetheringManager.GetCurrentAccessPointConfiguration();

        tetheringConfig.Ssid(ssid);
        tetheringConfig.Passphrase(password);

        tetheringManager.ConfigureAccessPointAsync(tetheringConfig).get();

        try
        {
            auto status = tetheringManager.StartTetheringAsync().get();
            if (status.Status() == TetheringOperationStatus::Success)
            {
                std::wcout << L"[+] Hotspot started successfully!" << std::endl;
            }
            else
            {
                std::wcout << L"[-] Failed to start hotspot." << std::endl;
            }
        }
        catch (const winrt::hresult_error&)
        {
            std::wcout << L"[-] Unable to start the access point." << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void StopHotspot()
{
    try
    {
        init_apartment();

        auto profile = NetworkInformation::GetInternetConnectionProfile();
        auto tetheringManager = NetworkOperatorTetheringManager::CreateFromConnectionProfile(profile);

        auto result = tetheringManager.StopTetheringAsync().get();
        if (result.Status() == TetheringOperationStatus::Success)
        {
            std::wcout << L"[+] Hotspot stopped successfully!" << std::endl;
        }
        else
        {
            std::wcout << L"[-] Failed to stop hotspot." << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " -start <SSID> <PASSWORD> | -stop" << std::endl;
        return 1;
    }

    std::string command = argv[1];

    if (command == "-start")
    {
        if (argc != 4)
        {
            std::cerr << "Usage: " << argv[0] << " -start <SSID> <PASSWORD>" << std::endl;
            return 1;
        }

        std::wstring ssid(argv[2], argv[2] + strlen(argv[2]));
        std::wstring password(argv[3], argv[3] + strlen(argv[3]));

        if (password.length() < 8 || password.length() > 63)
        {
            std::cerr << "[-] Password must be between 8 and 63 characters." << std::endl;
            return 1;
        }

        StartHotspot(ssid, password);
    }
    else if (command == "-stop")
    {
        StopHotspot();
    }
    else
    {
        std::cerr << "Invalid argument. Use -start or -stop." << std::endl;
        return 1;
    }

    return 0;
}
