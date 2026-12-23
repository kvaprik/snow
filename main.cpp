#pragma once
#include <string>
#include <atomic>
#include <mutex>
#include <thread>
#include <functional>

namespace tweaks {

// --- Глобальное состояние (потокобезопасно) ---
extern std::atomic<bool> g_busy;
extern std::atomic<bool> g_isAdmin;
extern std::mutex      g_logMutex;
extern std::string     g_lastLog;

void SetLog(const std::string& msg);
std::string GetLog();

// --- Администратор / UAC ---
bool IsRunAsAdmin();
bool RelaunchAsAdmin();

// --- Инфраструктура фоновых задач ---
void RunTask(const std::function<void()>& fn, const std::string& label);
void JoinWorker();

// --- Реестр ---
bool RegSetDWORD(HKEY root, const wchar_t* subKey, const wchar_t* value, DWORD data);
bool RegSetString(HKEY root, const wchar_t* subKey, const wchar_t* value, const std::wstring& data);
bool RegGetDWORD(HKEY root, const wchar_t* subKey, const wchar_t* value, DWORD& out);

// --- Твики: Система и Питание ---
void EnableUltimatePerformance();
void DisableGameDVR();
void DisableMouseAcceleration();
void EnableHwGpuScheduling();
void DisableStickyKeys();
void DisableService(const wchar_t* svcName, const std::string& label);

// --- Твики: Сеть ---
void DisableNagle();
void FlushDns();
void DisableNetworkThrottling();

// --- Очистка ---
uint64_t CleanDirectory(const std::wstring& path, int& filesDeleted);
uint64_t CleanTempAndPrefetch();
uint64_t CleanShaderCache();

// --- Бэкап ---
bool CreateRestorePoint();
bool ExportRegistryBackup();

// --- Пресеты ---
void ApplyPresetGame();
void ApplyPresetEsport();
void ApplyPresetDefault();

} // namespace tweaks
