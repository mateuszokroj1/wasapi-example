#include <iostream>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <combaseapi.h>

int main()
{
    constexpr CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
    constexpr IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
    constexpr IID IID_IAudioClient = __uuidof(IAudioClient);

    HRESULT hr = CoInitialize(NULL);
    if (hr != S_OK)
    {
        std::cerr << "Failed to initialize COM." << std::endl;
        return -1;
    }

    IMMDeviceEnumerator* device_enumerator = nullptr;

    hr = CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void**)&device_enumerator);

if(hr != S_OK)
{
    std::cerr << "Failed to create device enumerator." << std::endl;
    LPVOID lpMsgBuf;
    if (FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        hr,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR) &lpMsgBuf,
        0, NULL) == 0) {
        MessageBox(NULL, TEXT("FormatMessage failed"), TEXT("Error"), MB_OK);
        ExitProcess(hr);
    }

    MessageBox(NULL, (LPCTSTR)lpMsgBuf, TEXT("Error"), MB_OK);

    return -1;
}

    IMMDeviceCollection* device_collection = nullptr;

device_enumerator->EnumAudioEndpoints(EDataFlow::eCapture, DEVICE_STATE_ACTIVE, &device_collection);
UINT device_count = 0;
device_collection->GetCount(&device_count);
    std::cout << "Device count: " << device_count << std::endl;

for (UINT i = 0; i < device_count; ++i)
{
    IMMDevice* device = nullptr;
device_collection->Item(i, &device);
    IAudioClient* audio_client = nullptr;
LPWSTR device_id = nullptr;
device->GetId(&device_id);

std::cout << "Device ID: " << device_id << std::endl;

    device->Activate(IID_IAudioClient, CLSCTX_ALL, NULL, (void**)&audio_client);

    // Do something with the audio client...

    audio_client->Release();
    device->Release();
}

device_collection->Release();
device_enumerator->Release();

CoUninitialize();
    return 0;
}