#pragma once
#include <windows.h>
#define VS_MAPPING_NAME L"Local\\VirtualSpecsState_v1"
#define VS_MUTEX_NAME   L"Local\\VirtualSpecsApp_v1"
typedef struct {
    volatile LONG enabled;
    volatile LONG hits;
    ULONGLONG ram_bytes;    // reported installed RAM
    ULONGLONG vram_bytes;   // reported GPU memory
    wchar_t gpu_name[96];   // reported NVIDIA GPU name (empty = leave real name alone)
    wchar_t driver[32];     // real NVIDIA driver version, shown by the faked nvidia-smi
} VS_STATE;
