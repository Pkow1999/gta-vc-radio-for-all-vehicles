#include "pch.h"
#include <stdint.h>

#define VERSION (*(uint8_t*)0x608578)
#define JP 0x44
#define RETAIL_1_0 0x5D
#define RETAIL_1_1 0x81
#define STEAM_RGL 0x5B
#define GREEN_PEPPER 0xA1

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    DWORD original_protection_status;
    DWORD tmp_protection_status;
    
    unsigned char* car_radio_on = nullptr;
    unsigned char* car_radio_tune_in = nullptr;
    unsigned char* car_radio_remember = nullptr;

    unsigned char* heli_radio_on = nullptr;
    unsigned char* heli_radio_tune_in = nullptr;
    unsigned char* heli_radio_remember = nullptr;

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        Sleep(1000);  // arbitary sleep

        if (VERSION == RETAIL_1_0)
        {
            car_radio_on = (unsigned char*)0x5FB824;
            car_radio_tune_in = (unsigned char*)0x5FA4CC;
            car_radio_remember = (unsigned char*)0x5FBE14;

            heli_radio_on = (unsigned char*)0x5FB813;
            heli_radio_tune_in = (unsigned char*)0x5FA4B4;
            heli_radio_remember = (unsigned char*)0x5FBE03;
        }
        else if (VERSION == STEAM_RGL)
        {
            car_radio_on = (unsigned char*)0x5FB484;
            car_radio_tune_in = (unsigned char*)0x5FA12C;
            car_radio_remember = (unsigned char*)0x5FBA74;

            heli_radio_on = (unsigned char*)0x5FB473;
            heli_radio_tune_in = (unsigned char*)0x5FA114;
            heli_radio_remember = (unsigned char*)0x5FBA63;
        }
        else {
            return TRUE;
        }
        VirtualProtect(car_radio_on, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *car_radio_on = 0;
        VirtualProtect(car_radio_on, 1, original_protection_status, &tmp_protection_status);
        VirtualProtect(car_radio_tune_in, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *car_radio_tune_in = 0;
        VirtualProtect(car_radio_tune_in, 1, original_protection_status, &tmp_protection_status);
        VirtualProtect(car_radio_remember, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *car_radio_remember = 0;
        VirtualProtect(car_radio_remember, 1, original_protection_status, &tmp_protection_status);

        VirtualProtect(heli_radio_on, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *heli_radio_on = 0;
        VirtualProtect(heli_radio_on, 1, original_protection_status, &tmp_protection_status);
        VirtualProtect(heli_radio_tune_in, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *heli_radio_tune_in = 0;
        VirtualProtect(heli_radio_tune_in, 1, original_protection_status, &tmp_protection_status);
        VirtualProtect(heli_radio_remember, 1, PAGE_EXECUTE_READWRITE, &original_protection_status);
        *heli_radio_remember = 0;
        VirtualProtect(heli_radio_remember, 1, original_protection_status, &tmp_protection_status);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

