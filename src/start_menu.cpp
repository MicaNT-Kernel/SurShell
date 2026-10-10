// ============================================================================
// SurShell: Sovereign Clean-Room Modern ISO C++23 Desktop Shell for MicaNT
// (src/start_menu.cpp)
// ============================================================================

#include "surshell/start_menu.hpp"
#include "surshell/theme.hpp"
#include "surshell/icons.hpp"
#include "surshell/kernel_bridge.hpp"
#include <algorithm>
#include <filesystem>

namespace surshell {

StartMenu::StartMenu() {
    // Populate default sovereign applications for MicaNT
    registerApp(ShellAppEntry{
        .id = "cmd",
        .title = "Command Prompt",
        .subtitle = "Sovereign NT C++23 CLI",
        .executablePath = "C:\\Windows\\System32\\cmd.exe",
        .arguments = "",
        .iconGlyph = ">_",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = true,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "explorer",
        .title = "File Explorer",
        .subtitle = "Cabinet File Manager",
        .executablePath = "C:\\Windows\\explorer.exe",
        .arguments = "",
        .iconGlyph = "[E]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = true,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "taskmgr",
        .title = "Task Manager",
        .subtitle = "Vitals & Process Sandbox",
        .executablePath = "C:\\Windows\\System32\\taskmgr.exe",
        .arguments = "",
        .iconGlyph = "[T]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "sentinel",
        .title = "Sentinel Security",
        .subtitle = "Zero-Telemetry Guard",
        .executablePath = "C:\\Program Files\\Sentinel\\sentinel.exe",
        .arguments = "",
        .iconGlyph = "[S]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "network",
        .title = "Network Connections",
        .subtitle = "Ethernet & Wi-Fi Control",
        .executablePath = "C:\\Windows\\System32\\ncpa.cpl",
        .arguments = "",
        .iconGlyph = "[NET]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "prismx",
        .title = "PrismX 3D",
        .subtitle = "Mica Composition Engine",
        .executablePath = "C:\\Windows\\System32\\prismx_demo.exe",
        .arguments = "",
        .iconGlyph = "[P]",
        .category = AppCategory::Multimedia,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "settings",
        .title = "System Settings",
        .subtitle = "MicaNT Configuration",
        .executablePath = "C:\\Windows\\System32\\control.exe",
        .arguments = "",
        .iconGlyph = "[*]",
        .category = AppCategory::Settings,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "notepad",
        .title = "Sovereign Editor",
        .subtitle = "UTF-8 Source & Text Editor",
        .executablePath = "C:\\Windows\\notepad.exe",
        .arguments = "",
        .iconGlyph = "[T]",
        .category = AppCategory::Development,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "calc",
        .title = "Calculator",
        .subtitle = "Scientific & Standard Math",
        .executablePath = "C:\\Windows\\System32\\calc.exe",
        .arguments = "",
        .iconGlyph = "[CALC]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "run",
        .title = "Run...",
        .subtitle = "Open Program or Resource",
        .executablePath = "C:\\Windows\\System32\\run.exe",
        .arguments = "",
        .iconGlyph = "[RUN]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "regedit",
        .title = "Registry Editor",
        .subtitle = "MicaNT Sovereign Configuration Hive",
        .executablePath = "C:\\Windows\\regedit.exe",
        .arguments = "",
        .iconGlyph = "[REG]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "photos",
        .title = "Photos",
        .subtitle = "Sovereign Image & Photo Viewer",
        .executablePath = "C:\\Windows\\System32\\photos.exe",
        .arguments = "",
        .iconGlyph = "[P]",
        .category = AppCategory::Multimedia,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "paint",
        .title = "Paint",
        .subtitle = "Sovereign Vector & Pixel Canvas Studio",
        .executablePath = "C:\\Windows\\System32\\mspaint.exe",
        .arguments = "",
        .iconGlyph = "[PNT]",
        .category = AppCategory::Accessories,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "sysinfo",
        .title = "System Information",
        .subtitle = "Hardware Topology & Diagnostics",
        .executablePath = "C:\\Windows\\System32\\msinfo32.exe",
        .arguments = "",
        .iconGlyph = "[SYS]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "devmgmt",
        .title = "Device Manager",
        .subtitle = "Hardware Tree & Device Drivers",
        .executablePath = "C:\\Windows\\System32\\devmgmt.msc",
        .arguments = "",
        .iconGlyph = "[DEV]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "diskmgmt",
        .title = "Disk Management",
        .subtitle = "Volume Partitioning & Storage Geometry",
        .executablePath = "C:\\Windows\\System32\\diskmgmt.msc",
        .arguments = "",
        .iconGlyph = "[DSK]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "services",
        .title = "Services",
        .subtitle = "Service Control Manager & Daemons",
        .executablePath = "C:\\Windows\\System32\\services.msc",
        .arguments = "",
        .iconGlyph = "[SVC]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "eventvwr",
        .title = "Event Viewer",
        .subtitle = "Diagnostic & System Event Logs",
        .executablePath = "C:\\Windows\\System32\\eventvwr.msc",
        .arguments = "",
        .iconGlyph = "[LOG]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "app_hub",
        .title = "Sovereign App Hub",
        .subtitle = "winget Package Manager & Retail Suite",
        .executablePath = "C:\\Windows\\System32\\winget.exe",
        .arguments = "",
        .iconGlyph = "[HUB]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = true,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "micamgr",
        .title = "Mica Software Manager",
        .subtitle = "Sovereign Package Hub & App Store",
        .executablePath = "C:\\Program Files\\MicaSoftwareManager\\micamgr.exe",
        .arguments = "",
        .iconGlyph = "[MSM]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = true,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "terminal",
        .title = "Sovereign Terminal",
        .subtitle = "Tabbed ISO C++23 Modern Terminal",
        .executablePath = "C:\\Windows\\System32\\terminal.exe",
        .arguments = "",
        .iconGlyph = ">_",
        .category = AppCategory::Development,
        .pinnedToTaskbar = true,
        .pinnedToStart = true
    });

    registerApp(ShellAppEntry{
        .id = "taskview",
        .title = "Task View & Virtual Desktops",
        .subtitle = "Multi-Workspace Desktop Switcher",
        .executablePath = "C:\\Windows\\System32\\taskview.exe",
        .arguments = "",
        .iconGlyph = "[WIN]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    // Certified MicaNT Retail Applications (100% Native NT)
    registerApp(ShellAppEntry{
        .id = "7zip",
        .title = "7-Zip Archiver",
        .subtitle = "High-Ratio File Compression (LGPL-2.1)",
        .executablePath = "C:\\Program Files\\7-Zip\\7zFM.exe",
        .arguments = "",
        .iconGlyph = "[7Z]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "notepadplusplus",
        .title = "Notepad++",
        .subtitle = "Source Code & Text Editor (GPL-3.0)",
        .executablePath = "C:\\Program Files\\Notepad++\\notepad++.exe",
        .arguments = "",
        .iconGlyph = "[N++]",
        .category = AppCategory::Development,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "vlc",
        .title = "VLC Media Player",
        .subtitle = "Universal Media Player (GPL-2.0)",
        .executablePath = "C:\\Program Files\\VideoLAN\\VLC\\vlc.exe",
        .arguments = "",
        .iconGlyph = "[VLC]",
        .category = AppCategory::Multimedia,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "winmerge",
        .title = "WinMerge",
        .subtitle = "Visual Differencing & Merging (GPL-2.0)",
        .executablePath = "C:\\Program Files\\WinMerge\\WinMergeU.exe",
        .arguments = "",
        .iconGlyph = "[MRG]",
        .category = AppCategory::Development,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "everything",
        .title = "Everything Search",
        .subtitle = "Instant Filename Search (Freeware)",
        .executablePath = "C:\\Program Files\\Everything\\Everything.exe",
        .arguments = "",
        .iconGlyph = "[FND]",
        .category = AppCategory::Utilities,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "sumatrapdf",
        .title = "SumatraPDF",
        .subtitle = "Fast PDF & eBook Reader (GPL-3.0)",
        .executablePath = "C:\\Program Files\\SumatraPDF\\SumatraPDF.exe",
        .arguments = "",
        .iconGlyph = "[PDF]",
        .category = AppCategory::Accessories,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "wiztree",
        .title = "WizTree",
        .subtitle = "High-Speed MFT Disk Space Analyzer",
        .executablePath = "C:\\Program Files\\WizTree\\WizTree64.exe",
        .arguments = "",
        .iconGlyph = "[WIZ]",
        .category = AppCategory::SystemTools,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "putty",
        .title = "PuTTY",
        .subtitle = "SSH & Telnet Terminal Client (MIT)",
        .executablePath = "C:\\Program Files\\PuTTY\\putty.exe",
        .arguments = "",
        .iconGlyph = "[PUT]",
        .category = AppCategory::Development,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    registerApp(ShellAppEntry{
        .id = "wt",
        .title = "Windows Terminal",
        .subtitle = "Modern Tabbed Enterprise Terminal",
        .executablePath = "C:\\Windows\\System32\\wt.exe",
        .arguments = "",
        .iconGlyph = "[WT]",
        .category = AppCategory::Development,
        .pinnedToTaskbar = false,
        .pinnedToStart = false
    });

    // Sovereign Interactive Power Flyout Options
    powerOptions_ = {
        PowerOptionItem{.action = PowerAction::Sleep, .label = "Sleep", .description = "Save session in low power", .iconId = IconId::Sleep},
        PowerOptionItem{.action = PowerAction::Hibernate, .label = "Hibernate", .description = "Save session to disk", .iconId = IconId::Hibernate},
        PowerOptionItem{.action = PowerAction::Restart, .label = "Restart", .description = "Restart sovereign kernel", .iconId = IconId::Restart},
        PowerOptionItem{.action = PowerAction::ShutDown, .label = "Shut down", .description = "Turn off workstation", .iconId = IconId::Power},
        PowerOptionItem{.action = PowerAction::Lock, .label = "Lock", .description = "Lock workstation session", .iconId = IconId::Lock},
        PowerOptionItem{.action = PowerAction::SignOut, .label = "Sign out", .description = "Close apps and sign out", .iconId = IconId::SignOut}
    };

    // Sovereign Recommended Recent Activities
    recommendedItems_ = {
        RecommendedItem{.id = "rec1", .title = "explorer.hpp", .subtitle = "Recent C++ Header - Just now", .path = "C:\\source\\SurShell\\include\\surshell\\explorer.hpp", .iconId = IconId::FileCode},
        RecommendedItem{.id = "rec2", .title = "surshell.cpp", .subtitle = "Recent C++ Source - 10m ago", .path = "C:\\source\\SurShell\\src\\surshell.cpp", .iconId = IconId::FileCode},
        RecommendedItem{.id = "rec3", .title = "System32", .subtitle = "Frequently visited folder", .path = "C:\\Windows\\System32", .iconId = IconId::Folder},
        RecommendedItem{.id = "rec4", .title = "sentinel.exe", .subtitle = "Security daemon - 2h ago", .path = "C:\\Program Files\\Sentinel\\sentinel.exe", .iconId = IconId::SentinelSec}
    };

    discoverHostApplications();
    refreshFilter();
}

void StartMenu::discoverHostApplications() {
    std::string userProfile = "C:\\Users\\admin";
    if (const char* envProf = std::getenv("USERPROFILE"); envProf && envProf[0] != '\0') {
        userProfile = envProf;
    }

    std::vector<std::string> searchPaths = {
        "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs",
        userProfile + "\\AppData\\Roaming\\Microsoft\\Windows\\Start Menu\\Programs",
        userProfile + "\\AppData\\Local\\Programs"
    };

    std::error_code ec;
    size_t addedCount = 0;

    for (const auto& rootPath : searchPaths) {
        if (!std::filesystem::exists(rootPath, ec)) continue;

        for (std::filesystem::recursive_directory_iterator it(rootPath, std::filesystem::directory_options::skip_permission_denied, ec), end;
             it != end; it.increment(ec)) {
            if (ec) {
                ec.clear();
                continue;
            }
            const auto& entry = *it;
            if (!entry.is_regular_file(ec)) continue;

            const auto ext = entry.path().extension().string();
            if (ext != ".lnk" && ext != ".exe") continue;

            std::string stem = entry.path().stem().string();
            if (stem.empty()) continue;

            std::string lowerStem = stem;
            std::transform(lowerStem.begin(), lowerStem.end(), lowerStem.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (lowerStem.find("uninstall") != std::string::npos ||
                lowerStem.find("help") != std::string::npos ||
                lowerStem.find("readme") != std::string::npos ||
                lowerStem.find("documentation") != std::string::npos ||
                lowerStem.find("website") != std::string::npos ||
                lowerStem.find("release notes") != std::string::npos ||
                lowerStem.find("command prompt") != std::string::npos ||
                lowerStem == "git cmd" ||
                lowerStem == "cmd" ||
                lowerStem == "file explorer" ||
                lowerStem == "task manager" ||
                lowerStem == "registry editor" ||
                lowerStem == "control panel") {
                continue;
            }

            bool exists = false;
            for (const auto& a : allApps_) {
                if (a.title == stem) {
                    exists = true;
                    break;
                }
            }
            if (exists) continue;

            AppCategory cat = AppCategory::Utilities;
            IconId icon = IconId::FileExecutable;

            if (lowerStem.find("studio") != std::string::npos || lowerStem.find("code") != std::string::npos ||
                lowerStem.find("git") != std::string::npos || lowerStem.find("python") != std::string::npos ||
                lowerStem.find("terminal") != std::string::npos || lowerStem.find("powershell") != std::string::npos) {
                cat = AppCategory::Development;
                icon = (lowerStem.find("terminal") != std::string::npos || lowerStem.find("powershell") != std::string::npos) ? IconId::Terminal : IconId::FileCode;
            } else if (lowerStem.find("chrome") != std::string::npos || lowerStem.find("edge") != std::string::npos ||
                       lowerStem.find("firefox") != std::string::npos || lowerStem.find("browser") != std::string::npos ||
                       lowerStem.find("netbird") != std::string::npos || lowerStem.find("discord") != std::string::npos) {
                cat = AppCategory::Utilities;
                icon = IconId::NetworkOnline;
            } else if (lowerStem.find("vlc") != std::string::npos || lowerStem.find("media") != std::string::npos ||
                       lowerStem.find("obs") != std::string::npos || lowerStem.find("audio") != std::string::npos ||
                       lowerStem.find("video") != std::string::npos || lowerStem.find("player") != std::string::npos ||
                       lowerStem.find("music") != std::string::npos || lowerStem.find("4k") != std::string::npos) {
                cat = AppCategory::Multimedia;
                icon = IconId::MediaPlay;
            } else if (lowerStem.find("word") != std::string::npos || lowerStem.find("excel") != std::string::npos ||
                       lowerStem.find("powerpoint") != std::string::npos || lowerStem.find("outlook") != std::string::npos ||
                       lowerStem.find("onenote") != std::string::npos || lowerStem.find("notepad") != std::string::npos ||
                       lowerStem.find("office") != std::string::npos) {
                cat = AppCategory::Accessories;
                icon = IconId::FileText;
            } else if (lowerStem.find("settings") != std::string::npos || lowerStem.find("control") != std::string::npos ||
                       lowerStem.find("taskmgr") != std::string::npos || lowerStem.find("disk") != std::string::npos ||
                       lowerStem.find("security") != std::string::npos) {
                cat = AppCategory::SystemTools;
                icon = IconId::Settings;
            } else if (lowerStem.find("calc") != std::string::npos) {
                cat = AppCategory::Utilities;
                icon = IconId::Calculator;
            }

            allApps_.push_back(ShellAppEntry{
                .id = "host_" + std::to_string(addedCount++),
                .title = stem,
                .subtitle = "Installed Application",
                .executablePath = entry.path().string(),
                .arguments = "",
                .iconGlyph = "[A]",
                .category = cat,
                .pinnedToTaskbar = false,
                .pinnedToStart = false
            });
        }
    }

    refreshFilter();
}

void StartMenu::registerApp(ShellAppEntry app) {
    allApps_.push_back(std::move(app));
    refreshFilter();
}

void StartMenu::unregisterApp(std::string_view appId) {
    std::erase_if(allApps_, [&](const ShellAppEntry& a) { return a.id == appId; });
    refreshFilter();
}

void StartMenu::addRecommendedItem(RecommendedItem item) {
    recommendedItems_.push_back(std::move(item));
}

void StartMenu::open() noexcept {
    isOpen_ = true;
    viewMode_ = StartViewMode::Pinned;
    isPowerFlyoutOpen_ = false;
    isUserFlyoutOpen_ = false;
    searchQuery_.clear();
    allAppsScrollY_ = 0;
    refreshFilter();
}

void StartMenu::close() noexcept {
    isOpen_ = false;
    isPowerFlyoutOpen_ = false;
    isUserFlyoutOpen_ = false;
    closeContextMenu();
    searchQuery_.clear();
}

void StartMenu::toggle() noexcept {
    if (isOpen_) close();
    else open();
}

void StartMenu::setSearchQuery(std::string query) {
    searchQuery_ = std::move(query);
    refreshFilter();
}

void StartMenu::handleCharInput(char c) {
    if (c >= 32 && c <= 126) {
        searchQuery_.push_back(c);
        refreshFilter();
    }
}

void StartMenu::handleBackspace() {
    if (!searchQuery_.empty()) {
        searchQuery_.pop_back();
        refreshFilter();
    }
}

void StartMenu::refreshFilter() {
    allAppsScrollY_ = 0;
    filteredApps_.clear();
    if (searchQuery_.empty()) {
        filteredApps_ = allApps_;
    } else {
        std::string lowerQuery = searchQuery_;
        std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

        for (const auto& app : allApps_) {
            std::string lowerTitle = app.title;
            std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

            std::string lowerId = app.id;
            std::transform(lowerId.begin(), lowerId.end(), lowerId.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

            std::string lowerExe = app.executablePath;
            std::transform(lowerExe.begin(), lowerExe.end(), lowerExe.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

            std::string lowerExeName = lowerExe;
            const size_t slashPos = lowerExe.find_last_of("\\/");
            if (slashPos != std::string::npos) {
                lowerExeName = lowerExe.substr(slashPos + 1);
            }

            if (lowerTitle.find(lowerQuery) != std::string::npos ||
                lowerId.find(lowerQuery) != std::string::npos ||
                lowerExeName.find(lowerQuery) != std::string::npos) {
                filteredApps_.push_back(app);
            }
        }
    }

    // Build Alphabetical A-Z sorted apps and section header items
    sortedAllApps_ = filteredApps_;
    std::sort(sortedAllApps_.begin(), sortedAllApps_.end(), [](const ShellAppEntry& a, const ShellAppEntry& b) {
        std::string sa = a.title;
        std::string sb = b.title;
        for (char& c : sa) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        for (char& c : sb) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return sa < sb;
    });

    allAppsList_.clear();
    char currentLetter = '\0';
    for (size_t i = 0; i < sortedAllApps_.size(); ++i) {
        const auto& app = sortedAllApps_[i];
        char firstChar = app.title.empty() ? '#' : app.title[0];
        char sectionLetter = std::isalpha(static_cast<unsigned char>(firstChar))
            ? static_cast<char>(std::toupper(static_cast<unsigned char>(firstChar)))
            : '#';
        if (sectionLetter != currentLetter) {
            currentLetter = sectionLetter;
            allAppsList_.push_back(AllAppsListItem{
                .isHeader = true,
                .letter = currentLetter,
                .appIndex = 0,
                .height = 28
            });
        }
        allAppsList_.push_back(AllAppsListItem{
            .isHeader = false,
            .letter = currentLetter,
            .appIndex = i,
            .height = 42
        });
    }
}

void StartMenu::openContextMenu(Point pt, const ShellAppEntry& app) {
    startContextMenu_.isOpen = true;
    startContextMenu_.position = pt;
    startContextMenu_.hoveredIndex = -1;
    startContextMenu_.targetApp = app;
    startContextMenu_.items.clear();

    startContextMenu_.items.push_back(StartContextMenuItem{
        .id = "open",
        .label = "Open",
        .iconId = IconId::MediaPlay
    });

    startContextMenu_.items.push_back(StartContextMenuItem{
        .id = "run_admin",
        .label = "Run as administrator",
        .iconId = IconId::ShieldAdmin
    });

    startContextMenu_.items.push_back(StartContextMenuItem{
        .id = "sep1",
        .label = "",
        .iconId = IconId::FileGeneric,
        .isSeparator = true
    });

    const bool isTbPinned = isTaskbarPinned_ ? isTaskbarPinned_(app.id) : app.pinnedToTaskbar;
    if (isTbPinned) {
        startContextMenu_.items.push_back(StartContextMenuItem{
            .id = "unpin_taskbar",
            .label = "Unpin from taskbar",
            .iconId = IconId::Delete
        });
    } else {
        startContextMenu_.items.push_back(StartContextMenuItem{
            .id = "pin_taskbar",
            .label = "Pin to taskbar",
            .iconId = IconId::StartPrism
        });
    }

    if (app.pinnedToStart) {
        startContextMenu_.items.push_back(StartContextMenuItem{
            .id = "unpin_start",
            .label = "Unpin from Start",
            .iconId = IconId::Delete
        });
    } else {
        startContextMenu_.items.push_back(StartContextMenuItem{
            .id = "pin_start",
            .label = "Pin to Start",
            .iconId = IconId::StartPrism
        });
    }

    const int32_t menuW = 200;
    int32_t menuH = 12;
    for (const auto& it : startContextMenu_.items) {
        menuH += it.isSeparator ? 6 : 26;
    }

    startContextMenu_.bounds = Rect{pt.x, pt.y, menuW, menuH};
}

void StartMenu::closeContextMenu() noexcept {
    startContextMenu_.isOpen = false;
    startContextMenu_.hoveredIndex = -1;
    startContextMenu_.targetApp = ShellAppEntry{};
}

void StartMenu::setAppPinnedToStart(std::string_view appId, bool pinned) {
    for (auto& app : allApps_) {
        if (app.id == appId) {
            app.pinnedToStart = pinned;
            break;
        }
    }
    refreshFilter();
}

void StartMenu::renderContextMenu(Surface& surface) const {
    if (!startContextMenu_.isOpen) return;

    const auto& palette = ThemeManager::instance().palette();
    surface.drawDropShadow(startContextMenu_.bounds, 14, 0.55f);
    surface.applyAcrylicTint(startContextMenu_.bounds, palette.startMenuBg, 8);
    surface.drawRoundedRect(startContextMenu_.bounds, 8, palette.startMenuBorder, false);

    int32_t itemY = startContextMenu_.bounds.y + 6;
    for (size_t i = 0; i < startContextMenu_.items.size(); ++i) {
        auto& item = const_cast<StartContextMenuItem&>(startContextMenu_.items[i]);
        if (item.isSeparator) {
            item.bounds = Rect{startContextMenu_.bounds.x + 8, itemY + 2, startContextMenu_.bounds.width - 16, 1};
            surface.fillRect(item.bounds, palette.startCardBorder);
            itemY += 6;
        } else {
            item.bounds = Rect{startContextMenu_.bounds.x + 4, itemY, startContextMenu_.bounds.width - 8, 24};
            const bool isHovered = (static_cast<int32_t>(i) == startContextMenu_.hoveredIndex);
            if (isHovered) {
                surface.drawRoundedRect(item.bounds, 4, palette.startCardHover, true);
                surface.drawRoundedRect(item.bounds, 4, palette.accentColor, false);
            }

            IconRenderer::draw(surface, item.iconId, Rect{item.bounds.x + 6, item.bounds.y + 4, 16, 16},
                               isHovered ? std::make_optional(palette.accentColor) : std::nullopt);

            const Color txtCol = isHovered ? palette.textPrimary : Color::fromHex(0xCBD5E1);
            surface.drawString(item.bounds.x + 28, item.bounds.y + 6, item.label, txtCol, 1);
            itemY += 26;
        }
    }
}

Rect StartMenu::calculateBounds(uint32_t screenWidth, uint32_t screenHeight, int32_t taskbarHeight) const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    const int32_t w = metrics.startMenuWidth;
    const int32_t h = metrics.startMenuHeight;
    const int32_t margin = metrics.startMenuFloatingMargin;

    int32_t startX = 14;
    if (metrics.taskbarAlignment == TaskbarAlignment::Center) {
        startX = (static_cast<int32_t>(screenWidth) - w) / 2;
    }
    const int32_t startY = static_cast<int32_t>(screenHeight) - taskbarHeight - h - margin;
    return Rect{startX, startY, w, h};
}

Rect StartMenu::powerButtonBounds(Rect menuBounds) const noexcept {
    const int32_t footerY = menuBounds.bottom() - 56;
    return Rect{menuBounds.right() - 50, footerY + 10, 34, 34};
}

Rect StartMenu::userButtonBounds(Rect menuBounds) const noexcept {
    const int32_t footerY = menuBounds.bottom() - 56;
    return Rect{menuBounds.x + 16, footerY + 8, 220, 38};
}

Rect StartMenu::allAppsButtonBounds(Rect menuBounds) const noexcept {
    return Rect{menuBounds.right() - 110, menuBounds.y + 74, 90, 24};
}

Rect StartMenu::powerFlyoutBounds(Rect menuBounds) const noexcept {
    const int32_t fw = 220;
    const int32_t itemH = 34;
    const int32_t fh = static_cast<int32_t>(powerOptions_.size()) * itemH + 24;
    return Rect{menuBounds.right() - fw - 16, menuBounds.bottom() - 60 - fh, fw, fh};
}

Rect StartMenu::userFlyoutBounds(Rect menuBounds) const noexcept {
    const int32_t fw = 210;
    const int32_t fh = 3 * 34 + 24;
    return Rect{menuBounds.x + 16, menuBounds.bottom() - 60 - fh, fw, fh};
}

void StartMenu::onMouseMove(Point pt, Rect menuBounds) {
    if (!isOpen_) {
        hoveredAppIndex_ = -1;
        hoveredRecommendedIndex_ = -1;
        hoveredPowerFlyoutIndex_ = -1;
        hoveredUserFlyoutIndex_ = -1;
        isAllAppsButtonHovered_ = false;
        isPowerButtonHovered_ = false;
        isUserButtonHovered_ = false;
        return;
    }

    // Check Start Context Menu if open
    if (startContextMenu_.isOpen) {
        startContextMenu_.hoveredIndex = -1;
        if (startContextMenu_.bounds.contains(pt)) {
            for (size_t i = 0; i < startContextMenu_.items.size(); ++i) {
                if (startContextMenu_.items[i].bounds.contains(pt) && !startContextMenu_.items[i].isSeparator) {
                    startContextMenu_.hoveredIndex = static_cast<int32_t>(i);
                    break;
                }
            }
            return;
        }
    }

    // Check Power Flyout if open
    if (isPowerFlyoutOpen_) {
        const Rect pfb = powerFlyoutBounds(menuBounds);
        if (pfb.contains(pt)) {
            hoveredPowerFlyoutIndex_ = (pt.y - (pfb.y + 12)) / 34;
            if (hoveredPowerFlyoutIndex_ < 0 || hoveredPowerFlyoutIndex_ >= static_cast<int32_t>(powerOptions_.size())) {
                hoveredPowerFlyoutIndex_ = -1;
            }
            return;
        }
        hoveredPowerFlyoutIndex_ = -1;
    }

    // Check User Flyout if open
    if (isUserFlyoutOpen_) {
        const Rect ufb = userFlyoutBounds(menuBounds);
        if (ufb.contains(pt)) {
            hoveredUserFlyoutIndex_ = (pt.y - (ufb.y + 12)) / 34;
            if (hoveredUserFlyoutIndex_ < 0 || hoveredUserFlyoutIndex_ >= 3) {
                hoveredUserFlyoutIndex_ = -1;
            }
            return;
        }
        hoveredUserFlyoutIndex_ = -1;
    }

    if (!menuBounds.contains(pt)) {
        hoveredAppIndex_ = -1;
        hoveredRecommendedIndex_ = -1;
        isAllAppsButtonHovered_ = false;
        isPowerButtonHovered_ = false;
        isUserButtonHovered_ = false;
        return;
    }

    // Footer button hit tests
    isPowerButtonHovered_ = powerButtonBounds(menuBounds).contains(pt);
    isUserButtonHovered_ = userButtonBounds(menuBounds).contains(pt);
    isAllAppsButtonHovered_ = allAppsButtonBounds(menuBounds).contains(pt);

    hoveredAppIndex_ = -1;
    hoveredRecommendedIndex_ = -1;

    if (viewMode_ == StartViewMode::Pinned) {
        // Pinned 2-column app cards
        const int32_t gridStartX = menuBounds.x + 20;
        const int32_t gridStartY = menuBounds.y + 106;
        const int32_t cardW = (menuBounds.width - 50) / 2;
        const int32_t cardH = 50;
        const int32_t cardGap = 8;
        const size_t maxDisplay = std::min(filteredApps_.size(), static_cast<size_t>(6));

        for (size_t i = 0; i < maxDisplay; ++i) {
            const int32_t col = static_cast<int32_t>(i % 2);
            const int32_t row = static_cast<int32_t>(i / 2);
            Rect cardRect{gridStartX + col * (cardW + cardGap), gridStartY + row * (cardH + cardGap), cardW, cardH};
            if (cardRect.contains(pt)) {
                hoveredAppIndex_ = static_cast<int32_t>(i);
                break;
            }
        }

        // Recommended items (2 columns x 2 rows)
        const int32_t recStartY = gridStartY + 3 * (cardH + cardGap) + 38;
        const int32_t recH = 46;
        const size_t maxRec = std::min(recommendedItems_.size(), static_cast<size_t>(4));
        for (size_t i = 0; i < maxRec; ++i) {
            const int32_t col = static_cast<int32_t>(i % 2);
            const int32_t row = static_cast<int32_t>(i / 2);
            Rect recRect{gridStartX + col * (cardW + cardGap), recStartY + row * (recH + cardGap), cardW, recH};
            if (recRect.contains(pt)) {
                hoveredRecommendedIndex_ = static_cast<int32_t>(i);
                break;
            }
        }
    } else {
        // All Apps vertical list with letter headers and scrolling
        const int32_t listStartX = menuBounds.x + 20;
        const int32_t listStartY = menuBounds.y + 106;
        const int32_t footerY = menuBounds.bottom() - 56;
        const int32_t viewportH = (footerY - 10) - listStartY;
        const int32_t rowW = menuBounds.width - 56;

        if (pt.x >= listStartX && pt.x <= listStartX + rowW && pt.y >= listStartY && pt.y <= listStartY + viewportH) {
            int32_t curY = listStartY - allAppsScrollY_;
            for (const auto& item : allAppsList_) {
                const int32_t itemH = item.height;
                if (!item.isHeader && curY >= listStartY && (curY + itemH) <= (listStartY + viewportH)) {
                    Rect rowRect{listStartX, curY, rowW, itemH};
                    if (rowRect.contains(pt)) {
                        hoveredAppIndex_ = static_cast<int32_t>(item.appIndex);
                        break;
                    }
                }
                curY += itemH + 4;
            }
        }
    }
}

void StartMenu::onMouseDown(Point pt, MouseButton button, Rect menuBounds) {
    if (!isOpen_) return;

    // 0. Context menu handling
    if (startContextMenu_.isOpen) {
        if (startContextMenu_.bounds.contains(pt)) {
            if (button == MouseButton::Left) {
                for (const auto& item : startContextMenu_.items) {
                    if (item.bounds.contains(pt) && !item.isSeparator) {
                        const std::string action = item.id;
                        const ShellAppEntry tApp = startContextMenu_.targetApp;
                        closeContextMenu();
                        if (contextMenuCallback_) {
                            contextMenuCallback_(action, tApp);
                        }
                        return;
                    }
                }
            }
            return;
        }
        closeContextMenu();
    }

    // 0b. Right-click context menu triggering
    if (button == MouseButton::Right) {
        if (viewMode_ == StartViewMode::Pinned) {
            if (hoveredAppIndex_ >= 0 && hoveredAppIndex_ < static_cast<int32_t>(filteredApps_.size())) {
                openContextMenu(pt, filteredApps_[static_cast<size_t>(hoveredAppIndex_)]);
                return;
            }
        } else {
            if (hoveredAppIndex_ >= 0 && hoveredAppIndex_ < static_cast<int32_t>(sortedAllApps_.size())) {
                openContextMenu(pt, sortedAllApps_[static_cast<size_t>(hoveredAppIndex_)]);
                return;
            }
        }
        return;
    }

    if (button != MouseButton::Left) return;

    // 1. Power Flyout Click Handling
    if (isPowerFlyoutOpen_) {
        const Rect pfb = powerFlyoutBounds(menuBounds);
        if (pfb.contains(pt)) {
            if (hoveredPowerFlyoutIndex_ >= 0 && hoveredPowerFlyoutIndex_ < static_cast<int32_t>(powerOptions_.size())) {
                const auto selectedAction = powerOptions_[static_cast<size_t>(hoveredPowerFlyoutIndex_)].action;
                if (powerCallback_) {
                    powerCallback_(selectedAction);
                }
                close();
                return;
            }
        }
        setPowerFlyoutOpen(false);
        return;
    }

    // 2. User Flyout Click Handling
    if (isUserFlyoutOpen_) {
        const Rect ufb = userFlyoutBounds(menuBounds);
        if (ufb.contains(pt)) {
            if (hoveredUserFlyoutIndex_ == 0) {
                // Account Settings
                for (const auto& a : allApps_) {
                    if (a.id == "settings") {
                        if (launchCallback_) launchCallback_(a);
                        break;
                    }
                }
            } else if (hoveredUserFlyoutIndex_ == 1) {
                // Lock
                if (powerCallback_) powerCallback_(PowerAction::Lock);
            } else if (hoveredUserFlyoutIndex_ == 2) {
                // Sign Out
                if (powerCallback_) powerCallback_(PowerAction::SignOut);
            }
            close();
            return;
        }
        setUserFlyoutOpen(false);
        return;
    }

    if (!menuBounds.contains(pt)) {
        close();
        return;
    }

    // 3. Power Button Click -> Toggle Power Flyout
    if (powerButtonBounds(menuBounds).contains(pt)) {
        togglePowerFlyout();
        return;
    }

    // 4. User Profile Button Click -> Toggle User Flyout
    if (userButtonBounds(menuBounds).contains(pt)) {
        toggleUserFlyout();
        return;
    }

    // 5. All Apps / Back Button Click
    if (allAppsButtonBounds(menuBounds).contains(pt)) {
        toggleViewMode();
        return;
    }

    // 5b. Scrollbar track click in All Apps mode
    if (viewMode_ == StartViewMode::AllApps && allAppsMaxScrollY_ > 0) {
        const int32_t listStartY = menuBounds.y + 106;
        const int32_t footerY = menuBounds.bottom() - 56;
        const int32_t viewportH = (footerY - 10) - listStartY;
        const Rect sbTrackRect{menuBounds.right() - 32, listStartY, 14, viewportH};
        if (sbTrackRect.contains(pt)) {
            const float ratio = static_cast<float>(pt.y - listStartY) / static_cast<float>(std::max(1, viewportH));
            allAppsScrollY_ = std::clamp(static_cast<int32_t>(ratio * allAppsMaxScrollY_), 0, allAppsMaxScrollY_);
            return;
        }
    }

    // 6. View Mode specific clicks
    if (viewMode_ == StartViewMode::Pinned) {
        // App Card Click
        if (hoveredAppIndex_ >= 0 && hoveredAppIndex_ < static_cast<int32_t>(filteredApps_.size())) {
            if (launchCallback_) {
                launchCallback_(filteredApps_[static_cast<size_t>(hoveredAppIndex_)]);
            }
            close();
            return;
        }

        // Recommended Item Click
        if (hoveredRecommendedIndex_ >= 0 && hoveredRecommendedIndex_ < static_cast<int32_t>(recommendedItems_.size())) {
            const auto& rec = recommendedItems_[static_cast<size_t>(hoveredRecommendedIndex_)];
            if (openItemCallback_) {
                openItemCallback_(rec.path);
            } else {
                // Fallback to launching matching app or file
                for (const auto& a : allApps_) {
                    if (a.executablePath == rec.path) {
                        if (launchCallback_) launchCallback_(a);
                        break;
                    }
                }
            }
            close();
            return;
        }
    } else {
        // All Apps List Row Click
        if (hoveredAppIndex_ >= 0 && hoveredAppIndex_ < static_cast<int32_t>(sortedAllApps_.size())) {
            if (launchCallback_) {
                launchCallback_(sortedAllApps_[static_cast<size_t>(hoveredAppIndex_)]);
            }
            close();
            return;
        }
    }
}

bool StartMenu::onMouseWheel(Point pt, int32_t delta, Rect menuBounds) {
    if (!isOpen_ || viewMode_ != StartViewMode::AllApps) return false;
    if (!menuBounds.contains(pt)) return false;

    const int32_t step = (delta > 0) ? -46 : 46;
    allAppsScrollY_ = std::clamp(allAppsScrollY_ + step, 0, allAppsMaxScrollY_);
    return true;
}

bool StartMenu::onKeyDown(KeyCode key, Rect menuBounds) {
    if (!isOpen_) return false;
    if (key == KeyCode::Escape) {
        close();
        return true;
    }
    if (viewMode_ == StartViewMode::AllApps) {
        if (key == KeyCode::Up) {
            allAppsScrollY_ = std::clamp(allAppsScrollY_ - 46, 0, allAppsMaxScrollY_);
            return true;
        } else if (key == KeyCode::Down) {
            allAppsScrollY_ = std::clamp(allAppsScrollY_ + 46, 0, allAppsMaxScrollY_);
            return true;
        } else if (key == KeyCode::PageUp) {
            allAppsScrollY_ = std::clamp(allAppsScrollY_ - 184, 0, allAppsMaxScrollY_);
            return true;
        } else if (key == KeyCode::PageDown) {
            allAppsScrollY_ = std::clamp(allAppsScrollY_ + 184, 0, allAppsMaxScrollY_);
            return true;
        }
    }
    return false;
}

void StartMenu::render(Surface& surface, Rect menuBounds) {
    if (!isOpen_) return;

    const auto& palette = ThemeManager::instance().palette();

    // 1. Soft deep drop shadow behind detached Start card
    surface.drawDropShadow(menuBounds, 18, 0.55f);

    // 2. Modern 14px rounded container with translucent Mica Acrylic blur
    surface.applyAcrylicTint(menuBounds, palette.startMenuBg, 10);
    surface.drawRoundedRect(menuBounds, 14, palette.startMenuBorder, false);

    // 3. Modern Search Pill at Top
    Rect searchBox{menuBounds.x + 20, menuBounds.y + 16, menuBounds.width - 40, 38};
    surface.drawRoundedRect(searchBox, 10, palette.startMenuSearchBg, true);
    surface.drawRoundedRect(searchBox, 10, palette.startMenuSearchBorder, false);

    // Procedural Search Icon
    IconRenderer::draw(surface, IconId::Search, Rect{searchBox.x + 12, searchBox.y + 11, 16, 16}, palette.accentColor);

    if (searchQuery_.empty()) {
        surface.drawString(searchBox.x + 36, searchBox.y + 14, "Search apps, settings, documents...", palette.textDisabled, 1);
    } else {
        std::string displayQuery = searchQuery_ + "|";
        surface.drawString(searchBox.x + 36, searchBox.y + 14, displayQuery, palette.textPrimary, 1);
    }

    // 4. Render Main Content Area
    if (viewMode_ == StartViewMode::Pinned) {
        renderPinnedView(surface, menuBounds);
    } else {
        renderAllAppsView(surface, menuBounds);
    }

    // 5. Bottom User Profile & Sovereign Power Controls Footer
    const int32_t footerY = menuBounds.bottom() - 56;
    surface.fillRect(Rect{menuBounds.x, footerY, menuBounds.width, 1}, palette.startMenuBorder);

    // User Profile Pill Button
    const Rect userBtn = userButtonBounds(menuBounds);
    if (isUserButtonHovered_ || isUserFlyoutOpen_) {
        surface.drawRoundedRect(userBtn, 6, Color::fromRgba(255, 255, 255, 20), true);
    }

    Rect avatarBox{userBtn.x + 4, userBtn.y + 3, 32, 32};
    surface.drawRoundedRect(avatarBox, 16, palette.accentColor, true);
    IconRenderer::draw(surface, IconId::User, Rect{avatarBox.x + 6, avatarBox.y + 6, 20, 20}, Color::fromHex(0x06090F));

    surface.drawString(avatarBox.right() + 10, userBtn.y + 6, KernelBridge::queryCurrentUserName(), palette.textPrimary, 1);
    surface.drawString(avatarBox.right() + 10, userBtn.y + 20, "MicaNT Administrator", palette.textSecondary, 1);

    // Dedicated Power Button with Universal IEC 5009 Standby Vector Icon
    const Rect powerBtn = powerButtonBounds(menuBounds);
    const Color powerBg = (isPowerButtonHovered_ || isPowerFlyoutOpen_)
        ? Color::fromRgba(255, 69, 58, 60)
        : Color::fromRgba(35, 48, 72, 140);
    const Color powerBorder = (isPowerButtonHovered_ || isPowerFlyoutOpen_)
        ? Color::fromHex(0xFF453A)
        : palette.startCardBorder;

    surface.drawRoundedRect(powerBtn, 17, powerBg, true);
    surface.drawRoundedRect(powerBtn, 17, powerBorder, false);

    IconRenderer::draw(surface, IconId::Power, Rect{powerBtn.x + 8, powerBtn.y + 8, 18, 18},
                       (isPowerButtonHovered_ || isPowerFlyoutOpen_) ? Color::fromHex(0xFF6B60) : palette.textPrimary);

    // 6. Floating Flyouts (rendered on top of Start Menu)
    if (isPowerFlyoutOpen_) {
        renderPowerFlyout(surface, powerFlyoutBounds(menuBounds));
    }
    if (isUserFlyoutOpen_) {
        renderUserFlyout(surface, userFlyoutBounds(menuBounds));
    }
    // 7. Context Menu (rendered on top of flyouts & cards)
    if (startContextMenu_.isOpen) {
        renderContextMenu(surface);
    }
}

void StartMenu::renderPinnedView(Surface& surface, Rect menuBounds) {
    const auto& palette = ThemeManager::instance().palette();

    // Header: Pinned Title & "All apps >" Button
    surface.drawString(menuBounds.x + 24, menuBounds.y + 76, "PINNED", palette.accentColor, 1);

    const Rect allAppsBtn = allAppsButtonBounds(menuBounds);
    if (isAllAppsButtonHovered_) {
        surface.drawRoundedRect(allAppsBtn, 4, Color::fromRgba(255, 255, 255, 20), true);
    }
    surface.drawString(allAppsBtn.x + 6, allAppsBtn.y + 6, "All apps", palette.textSecondary, 1);
    IconRenderer::draw(surface, IconId::NavForward, Rect{allAppsBtn.right() - 16, allAppsBtn.y + 5, 14, 14}, palette.textSecondary);

    // Pinned 2-Column Application Card Grid
    const int32_t gridStartX = menuBounds.x + 20;
    const int32_t gridStartY = menuBounds.y + 104;
    const int32_t cardW = (menuBounds.width - 50) / 2;
    const int32_t cardH = 50;
    const int32_t cardGap = 8;
    const size_t maxDisplay = std::min(filteredApps_.size(), static_cast<size_t>(6));

    for (size_t i = 0; i < maxDisplay; ++i) {
        const auto& app = filteredApps_[i];
        const int32_t col = static_cast<int32_t>(i % 2);
        const int32_t row = static_cast<int32_t>(i / 2);
        Rect cardRect{gridStartX + col * (cardW + cardGap), gridStartY + row * (cardH + cardGap), cardW, cardH};

        const bool isHovered = (static_cast<int32_t>(i) == hoveredAppIndex_);
        Color cardBg = isHovered ? palette.startCardHover : palette.startCardBg;
        Color borderCol = isHovered ? palette.accentColor : palette.startCardBorder;

        surface.drawRoundedRect(cardRect, 8, cardBg, true);
        surface.drawRoundedRect(cardRect, 8, borderCol, false);

        // Procedural Vector Icon tile (30x30)
        Rect iconTile{cardRect.x + 8, cardRect.y + 10, 30, 30};
        surface.drawRoundedRect(iconTile, 6, Color::fromRgba(25, 36, 56, 200), true);
        surface.drawRoundedRect(iconTile, 6, Color::fromRgba(48, 68, 104, 140), false);
        const Rect innerIcon{iconTile.x + 3, iconTile.y + 3, 24, 24};
        IconRenderer::draw(surface, IconRenderer::iconForAppId(app.id), innerIcon);

        // App Title
        surface.drawString(cardRect.x + 46, cardRect.y + 12, app.title, palette.textPrimary, 1);

        // App Subtitle / Description
        std::string dispSub = app.subtitle.empty() ? app.executablePath : app.subtitle;
        if (dispSub.size() > 22) dispSub = dispSub.substr(0, 20) + "..";
        surface.drawString(cardRect.x + 46, cardRect.y + 28, dispSub, palette.textSecondary, 1);
    }

    // Recommended Section
    const int32_t recHeaderY = gridStartY + 3 * (cardH + cardGap) + 14;
    surface.drawString(menuBounds.x + 24, recHeaderY, "RECOMMENDED", palette.textSecondary, 1);
    surface.drawString(menuBounds.right() - 80, recHeaderY, "More >", palette.accentSecondary, 1);
    surface.fillRect(Rect{menuBounds.x + 24, recHeaderY + 16, menuBounds.width - 48, 1}, palette.startCardBorder);

    // Recommended items (2 columns x 2 rows)
    const int32_t recStartY = recHeaderY + 24;
    const int32_t recH = 46;
    const size_t maxRec = std::min(recommendedItems_.size(), static_cast<size_t>(4));

    for (size_t i = 0; i < maxRec; ++i) {
        const auto& rec = recommendedItems_[i];
        const int32_t col = static_cast<int32_t>(i % 2);
        const int32_t row = static_cast<int32_t>(i / 2);
        Rect recRect{gridStartX + col * (cardW + cardGap), recStartY + row * (recH + cardGap), cardW, recH};

        const bool isHovered = (static_cast<int32_t>(i) == hoveredRecommendedIndex_);
        Color recBg = isHovered ? palette.startCardHover : Color::fromRgba(20, 28, 44, 160);
        Color borderCol = isHovered ? palette.accentColor : palette.startCardBorder;

        surface.drawRoundedRect(recRect, 6, recBg, true);
        surface.drawRoundedRect(recRect, 6, borderCol, false);

        // Vector Icon for recommended item
        IconRenderer::draw(surface, rec.iconId, Rect{recRect.x + 8, recRect.y + 11, 24, 24});

        // Title and description
        surface.drawString(recRect.x + 40, recRect.y + 10, rec.title, palette.textPrimary, 1);
        std::string dispSub = rec.subtitle;
        if (dispSub.size() > 20) dispSub = dispSub.substr(0, 18) + "..";
        surface.drawString(recRect.x + 40, recRect.y + 26, dispSub, palette.textSecondary, 1);
    }
}

void StartMenu::renderAllAppsView(Surface& surface, Rect menuBounds) {
    const auto& palette = ThemeManager::instance().palette();

    // Header: Back Button & "ALL APPLICATIONS"
    const Rect backBtn = allAppsButtonBounds(menuBounds);
    if (isAllAppsButtonHovered_) {
        surface.drawRoundedRect(backBtn, 4, Color::fromRgba(255, 255, 255, 20), true);
    }
    IconRenderer::draw(surface, IconId::NavBack, Rect{backBtn.x + 8, backBtn.y + 5, 14, 14}, palette.accentColor);
    surface.drawString(backBtn.x + 26, backBtn.y + 6, "Back", palette.accentColor, 1);

    std::string countTitle = "ALL APPLICATIONS (" + std::to_string(sortedAllApps_.size()) + ")";
    surface.drawString(menuBounds.x + 24, menuBounds.y + 76, countTitle, palette.accentColor, 1);
    surface.fillRect(Rect{menuBounds.x + 24, menuBounds.y + 96, menuBounds.width - 48, 1}, palette.startCardBorder);

    // Vertical List of Applications with Alphabetical A-Z Section Headers
    const int32_t listStartX = menuBounds.x + 20;
    const int32_t listStartY = menuBounds.y + 106;
    const int32_t footerY = menuBounds.bottom() - 56;
    const int32_t viewportH = (footerY - 10) - listStartY;
    const int32_t rowW = menuBounds.width - 56; // Leave space for scrollbar

    // Calculate total height of all headers and items
    int32_t totalHeight = 0;
    for (const auto& item : allAppsList_) {
        totalHeight += item.height + 4;
    }

    allAppsMaxScrollY_ = std::max(0, totalHeight - viewportH);
    allAppsScrollY_ = std::clamp(allAppsScrollY_, 0, allAppsMaxScrollY_);

    int32_t curY = listStartY - allAppsScrollY_;
    for (const auto& item : allAppsList_) {
        const int32_t itemH = item.height;

        if ((curY + itemH) >= listStartY && curY <= (listStartY + viewportH)) {
            if (item.isHeader) {
                // Alphabetical Section Header: [A], [B], [C] chip badge + subtle line divider
                Rect badgeRect{listStartX + 2, curY + 2, 24, 24};
                surface.drawRoundedRect(badgeRect, 4, palette.startCardBorder, false);
                surface.drawString(badgeRect.x + 8, badgeRect.y + 5, std::string(1, item.letter), palette.accentColor, 1);

                surface.fillRect(Rect{badgeRect.right() + 10, curY + 14, rowW - 36, 1}, palette.startCardBorder);
            } else {
                const auto& app = sortedAllApps_[item.appIndex];
                Rect rowRect{listStartX, curY, rowW, itemH};

                const bool isHovered = (static_cast<int32_t>(item.appIndex) == hoveredAppIndex_);
                Color rowBg = isHovered ? palette.startCardHover : palette.startCardBg;
                Color borderCol = isHovered ? palette.accentColor : palette.startCardBorder;

                surface.drawRoundedRect(rowRect, 6, rowBg, true);
                surface.drawRoundedRect(rowRect, 6, borderCol, false);

                // Vector Icon
                IconRenderer::draw(surface, IconRenderer::iconForAppId(app.id), Rect{rowRect.x + 10, rowRect.y + 9, 24, 24});

                // App Title and Subtitle (Two-line layout)
                surface.drawString(rowRect.x + 44, rowRect.y + 6, app.title, palette.textPrimary, 1);
                std::string dispSub = app.subtitle.empty() ? app.executablePath : app.subtitle;
                if (dispSub.size() > 30) dispSub = dispSub.substr(0, 28) + "..";
                surface.drawString(rowRect.x + 44, rowRect.y + 22, dispSub, palette.textSecondary, 1);

                // Category Tag on far right
                const char* catStr = "Tool";
                if (app.category == AppCategory::SystemTools) catStr = "System";
                else if (app.category == AppCategory::Development) catStr = "Dev";
                else if (app.category == AppCategory::Multimedia) catStr = "Media";
                else if (app.category == AppCategory::Settings) catStr = "Config";
                else if (app.category == AppCategory::Accessories) catStr = "Access";
                surface.drawString(rowRect.right() - 56, rowRect.y + 14, catStr, palette.accentSecondary, 1);
            }
        }

        curY += itemH + 4;
    }

    // Scrollbar track and thumb
    if (allAppsMaxScrollY_ > 0) {
        const int32_t sbTrackX = menuBounds.right() - 26;
        const int32_t sbTrackY = listStartY;
        const int32_t sbTrackW = 6;
        const int32_t sbTrackH = viewportH;

        surface.drawRoundedRect(Rect{sbTrackX, sbTrackY, sbTrackW, sbTrackH}, 3, Color::fromRgba(255, 255, 255, 18), true);

        const float viewRatio = static_cast<float>(viewportH) / static_cast<float>(std::max(1, totalHeight));
        const int32_t thumbH = std::clamp(static_cast<int32_t>(sbTrackH * viewRatio), 28, sbTrackH);
        const float scrollRatio = static_cast<float>(allAppsScrollY_) / static_cast<float>(allAppsMaxScrollY_);
        const int32_t thumbY = sbTrackY + static_cast<int32_t>((sbTrackH - thumbH) * scrollRatio);

        surface.drawRoundedRect(Rect{sbTrackX, thumbY, sbTrackW, thumbH}, 3, palette.accentColor, true);
    }
}

void StartMenu::renderPowerFlyout(Surface& surface, Rect flyoutBounds) {
    const auto& palette = ThemeManager::instance().palette();

    // Drop shadow
    surface.drawDropShadow(flyoutBounds, 16, 0.60f);

    // Frosted Acrylic container
    surface.applyAcrylicTint(flyoutBounds, palette.startMenuBg, 8);
    surface.drawRoundedRect(flyoutBounds, 10, palette.startMenuBorder, false);

    // Header label
    surface.drawString(flyoutBounds.x + 16, flyoutBounds.y + 10, "POWER OPTIONS", palette.accentColor, 1);
    surface.fillRect(Rect{flyoutBounds.x + 14, flyoutBounds.y + 24, flyoutBounds.width - 28, 1}, palette.startCardBorder);

    // List of power items
    const int32_t itemY = flyoutBounds.y + 30;
    const int32_t itemH = 32;

    for (size_t i = 0; i < powerOptions_.size(); ++i) {
        const auto& opt = powerOptions_[i];
        Rect itemRect{flyoutBounds.x + 8, itemY + static_cast<int32_t>(i) * itemH, flyoutBounds.width - 16, itemH - 2};

        const bool isHovered = (static_cast<int32_t>(i) == hoveredPowerFlyoutIndex_);
        if (isHovered) {
            Color hoverCol = (opt.action == PowerAction::ShutDown)
                ? Color::fromRgba(255, 69, 58, 60)
                : Color::fromRgba(255, 255, 255, 30);
            surface.drawRoundedRect(itemRect, 6, hoverCol, true);
            surface.drawRoundedRect(itemRect, 6, palette.accentColor, false);
        }

        // Icon
        Color iconTint = (opt.action == PowerAction::ShutDown) ? Color::fromHex(0xFF453A) : palette.textPrimary;
        IconRenderer::draw(surface, opt.iconId, Rect{itemRect.x + 8, itemRect.y + 6, 18, 18}, iconTint);

        // Label
        surface.drawString(itemRect.x + 36, itemRect.y + 9, opt.label, palette.textPrimary, 1);
    }
}

void StartMenu::renderUserFlyout(Surface& surface, Rect flyoutBounds) {
    const auto& palette = ThemeManager::instance().palette();

    // Drop shadow
    surface.drawDropShadow(flyoutBounds, 16, 0.60f);

    // Frosted Acrylic container
    surface.applyAcrylicTint(flyoutBounds, palette.startMenuBg, 8);
    surface.drawRoundedRect(flyoutBounds, 10, palette.startMenuBorder, false);

    // Header label
    surface.drawString(flyoutBounds.x + 16, flyoutBounds.y + 10, "USER ACCOUNT", palette.accentColor, 1);
    surface.fillRect(Rect{flyoutBounds.x + 14, flyoutBounds.y + 24, flyoutBounds.width - 28, 1}, palette.startCardBorder);

    struct UserOpt {
        const char* label;
        IconId icon;
    };
    UserOpt opts[] = {
        {"Account Settings", IconId::Settings},
        {"Lock Workstation", IconId::Lock},
        {"Sign Out", IconId::SignOut}
    };

    const int32_t itemY = flyoutBounds.y + 30;
    const int32_t itemH = 32;

    for (int32_t i = 0; i < 3; ++i) {
        Rect itemRect{flyoutBounds.x + 8, itemY + i * itemH, flyoutBounds.width - 16, itemH - 2};

        const bool isHovered = (i == hoveredUserFlyoutIndex_);
        if (isHovered) {
            surface.drawRoundedRect(itemRect, 6, Color::fromRgba(255, 255, 255, 30), true);
            surface.drawRoundedRect(itemRect, 6, palette.accentColor, false);
        }

        IconRenderer::draw(surface, opts[i].icon, Rect{itemRect.x + 8, itemRect.y + 6, 18, 18}, palette.textPrimary);
        surface.drawString(itemRect.x + 36, itemRect.y + 9, opts[i].label, palette.textPrimary, 1);
    }
}

} // namespace surshell
