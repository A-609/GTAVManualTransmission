#include "script.h"

#include "Constants.h"
#include "GitInfo.h"

#include "SteeringAnim.h"

#include "Compatibility.h"
#include "Input/keyboard.h"
#include "Memory/MemoryPatcher.hpp"
#include "Memory/VehicleExtensions.hpp"
#include "Memory/Versions.h"
#include "Util/FileVersion.h"
#include "Util/Logger.hpp"
#include "Util/Paths.h"

#include <inc/main.h>
#include <fmt/format.h>
#include <Psapi.h>
#include <filesystem>
#include <atomic>

namespace fs = std::filesystem;

void resolveVersion() {
    const int shvVersion = getGameVersion();

    logger.Write(INFO, "SHV API Game version: %s (%d)", eGameVersionToString(shvVersion).c_str(), shvVersion);
    // Also prints the other stuff, annoyingly.
    const SVersion exeVersion = getExeInfo();

    if (shvVersion >= 0 && shvVersion < G_VER_1_0_1604_0_STEAM) {
        logger.Write(WARN, "Outdated game version! Update your game.");
    }

    std::string reason;
    const int effective = ResolveEffectiveVersion(shvVersion, exeVersion, reason);

    if (exeVersion.Minor > kNewestKnownExeBuild) {
        logger.Write(WARN, "Game build %d.%d is newer than the last explicitly supported build (%d).",
                     exeVersion.Minor, exeVersion.Build, kNewestKnownExeBuild);
        logger.Write(WARN, "    Patterns/offsets are located by signature and validated at startup.");
        logger.Write(WARN, "    Features whose signature is not found are disabled instead of crashing.");
    }

    logger.Write(INFO, "Version resolution: %s", reason.c_str());
    logger.Write(INFO, "Using offsets based on version [%s] (%d)", eGameVersionToString(effective).c_str(), effective);

    MemoryPatcher::SetPatterns(effective);
    VehicleExtensions::SetVersion(effective);
}

void InitializePaths(HMODULE hInstance) {
    Paths::SetOurModuleHandle(hInstance);

    auto localAppDataPath       = Paths::GetLocalAppDataPath();
    auto localAppDataModPath    = localAppDataPath / Constants::iktDir / Constants::ModDir;
    std::string originalModPath = Paths::GetModuleFolder(hInstance) + std::string("\\") + Constants::ModDir;
    Paths::SetModPath(originalModPath);

    bool useAltModPath = false;
    if (std::filesystem::exists(localAppDataModPath)) {
        useAltModPath = true;
    }

    std::string modPath;
    std::string logFile;

    // Use LocalAppData if it already exists.
    if (useAltModPath) {
        modPath = localAppDataModPath.string();
        logFile = (localAppDataModPath / (Paths::GetModuleNameWithoutExtension(hInstance) + ".log")).string();
    } else {
        modPath = originalModPath;
        logFile = modPath + std::string("\\") + Paths::GetModuleNameWithoutExtension(hInstance) + ".log";
    }

    Paths::SetModPath(modPath);

    if (!fs::is_directory(modPath) || !fs::exists(modPath)) {
        fs::create_directories(modPath);
    }

    logger.SetFile(logFile);
    logger.Clear();

    if (logger.Error()) {
        modPath = localAppDataModPath.string();
        logFile = (localAppDataModPath / (Paths::GetModuleNameWithoutExtension(hInstance) + ".log")).string();
        fs::create_directories(modPath);

        Paths::SetModPath(modPath);
        logger.SetFile(logFile);

        fs::copy(fs::path(originalModPath), localAppDataModPath, fs::copy_options::update_existing | fs::copy_options::recursive);

        // Fix perms
        for (auto& path : fs::recursive_directory_iterator(localAppDataModPath)) {
            try {
                fs::permissions(path, fs::perms::all);
            } catch (std::exception& e) {
                logger.Write(ERROR, "Failed to set permissions on [%s]: %s.", path.path().string().c_str(), e.what());
            }
        }

        logger.ClearError();
        logger.Clear();
        logger.Write(WARN, "Copied to [%s] from [%s] due to read/write issues.", modPath.c_str(), originalModPath.c_str());
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
        case DLL_PROCESS_ATTACH: {
            InitializePaths(hInstance);
            logger.Write(INFO, "Manual Transmission %s (built %s %s) (%s)", Constants::DisplayVersion, __DATE__, __TIME__, GIT_HASH GIT_DIFF);
            logger.Write(INFO, "Date: %s", GetTimestampReadable(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()).c_str());
            resolveVersion();
            logger.Write(INFO, "Data path: %s", Paths::GetModPath().c_str());

            scriptRegister(hInstance, ScriptMain);
            scriptRegisterAdditionalThread(hInstance, NPCMain);

            logger.Write(INFO, "Script registered");
            break;
        }
        case DLL_PROCESS_DETACH: {
            scriptUnregister(hInstance);

            logger.Write(INFO, "[Patch] Init shutdown");
            const uint8_t expected = 7;
            uint8_t actual         = 0;

            if (MemoryPatcher::RevertGearboxPatches()) actual++;
            if (MemoryPatcher::RestoreSteeringAssist()) actual++;
            if (MemoryPatcher::RestoreSteeringControl()) actual++;
            if (MemoryPatcher::RestoreBrake()) actual++;
            if (MemoryPatcher::RestoreThrottle()) actual++;
            if (MemoryPatcher::RestoreThrottleControl()) actual++;
            if (MemoryPatcher::AbsPatcher.Restore()) actual++;

            if (actual == expected) {
                logger.Write(INFO, "[Patch] Script shut down cleanly");
            } else {
                logger.Write(ERROR, "[Patch] Script shut down with unrestored patches!");
            }

            resetSteeringMultiplier();
            logger.Write(DEBUG, "[Misc] Reset steering wheel multipliers");
            releaseCompatibility();
            logger.Write(DEBUG, "[Compat] Released libraries");

            SteeringAnimation::CancelAnimation();
            logger.Write(DEBUG, "[Anim] Cancelled custom animations");

            // This is where wheel stuff should've been explicitly shut down,
            // but due to GTA5.exe hanging, it's just left as-is.
            extern CarControls g_controls;
            g_controls.GetWheel().FreeDirectInput();
            break;
        }
        default:
            // Do nothing
            break;
    }
    return TRUE;
}
