#pragma once

/*#############################################################################
# Includes
#############################################################################*/

#include <iostream>
#include <string>
#include <cstdlib>   // For malloc/free
#include <unordered_map>
#include <functional> // For std::function
#include <string_view> // For std::string_view and std::wstring_view
#include <vector>    // For std::vector
#include <sstream>   // For std::istringstream
#include <iomanip>  // For std::put_time
#include <chrono>   // For std::chrono
#include <fstream>  // For std::ofstream
#include <filesystem> // For std::filesystem path

// Windows API includes
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsvc.h>  // For Service Control Manager functions
#include <tchar.h>   // For TCHAR string functions
#include <libloaderapi.h>
#include <shellapi.h> // For CommandLineToArgvW>
#include <tlhelp32.h> // For Process32First/Next
#include <shlwapi.h>  // For PathRemoveFileSpec, PathAppend

/*#############################################################################
# Pragma Linker Directives
#############################################################################*/

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "wtsapi32.lib")
#pragma comment(lib, "userenv.lib")

/*#############################################################################
# Defines
#############################################################################*/

#define SERVICE_NAME _T("tinky")  // Name of the service
#define SERVICE_DISPLAY_NAME _T("tinky")  // Display name of the service

/*#############################################################################
# Global Variables
#############################################################################*/

extern SERVICE_STATUS g_ServiceStatus;
extern SERVICE_STATUS_HANDLE g_ServiceStatusHandle;
extern HANDLE g_ServiceStopEvent;
extern PROCESS_INFORMATION g_ProcessInfo;
extern HANDLE g_WorkerThread;

/*#############################################################################
# Service Management Methods / tinky.cpp
#############################################################################*/

void Install();
void Start();
void Stop();
void Delete();

/*#############################################################################
# Service Implementation Methods / svc.cpp
#############################################################################*/

VOID WINAPI ServiceControlHandler(DWORD control);
VOID WINAPI ServiceMain(DWORD argc, LPTSTR *argv);

/*#############################################################################
# Utils Methods / Utils.cpp
#############################################################################*/

LPCTSTR GetErrorMessage();
DWORD GetProcessIdByName(const std::string& processName);
void DebugLogToFile(const std::string& message);