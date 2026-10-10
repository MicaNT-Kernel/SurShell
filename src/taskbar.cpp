// ============================================================================
// SurShell: Sovereign Clean-Room Modern ISO C++23 Desktop Shell for MicaNT
// (src/taskbar.cpp)
// ============================================================================

#include "surshell/taskbar.hpp"
#include "surshell/theme.hpp"
#include "surshell/icons.hpp"

namespace surshell {

Taskbar::Taskbar(uint32_t screenWidth, uint32_t screenHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight) {
    const auto& metrics = ThemeManager::instance().metrics();
    height_ = metrics.taskbarHeight;
    style_ = metrics.taskbarStyle;
    alignment_ = metrics.taskbarAlignment;
    recalculateLayout();
}

void Taskbar::setScreenSize(uint32_t width, uint32_t height) {
    screenWidth_ = width;
    screenHeight_ = height;
    recalculateLayout();
}

Rect Taskbar::bounds() const noexcept {
    const int32_t margin = (style_ == TaskbarStyle::FloatingIsland) ? 10 : 0;
    return Rect{0, static_cast<int32_t>(screenHeight_) - height_ - margin, static_cast<int32_t>(screenWidth_), height_ + margin};
}

void Taskbar::recalculateLayout() {
    const int32_t margin = (style_ == TaskbarStyle::FloatingIsland) ? 10 : 0;
    const int32_t tbY = static_cast<int32_t>(screenHeight_) - height_ - margin;
    const int32_t btnH = height_ - 8;

    if (style_ == TaskbarStyle::FloatingIsland) {
        // 1. Calculate Tray Island bounds on the right
        const int32_t trayContentWidth = tray_.preferredWidth();
        const int32_t trayIslandW = trayContentWidth + 24;
        trayIslandBounds_ = Rect{
            static_cast<int32_t>(screenWidth_) - trayIslandW - 14,
            tbY + 2,
            trayIslandW,
            height_ - 4
        };

        // 2. Calculate App Island bounds
        const int32_t startBtnW = 42;
        const int32_t searchBtnW = 38;
        const int32_t taskViewBtnW = 38;
        const int32_t taskItemW = 44;
        const int32_t itemGap = 6;
        const int32_t paddingX = 10;
        const int32_t totalTasksW = tasks_.empty() ? 0 : static_cast<int32_t>(tasks_.size()) * (taskItemW + itemGap);
        const int32_t appIslandW = paddingX * 2 + startBtnW + itemGap + searchBtnW + itemGap + taskViewBtnW + (totalTasksW > 0 ? (itemGap + totalTasksW) : 0);

        int32_t appIslandX = 14;
        if (alignment_ == TaskbarAlignment::Center) {
            appIslandX = (static_cast<int32_t>(screenWidth_) - appIslandW) / 2;
        }

        appIslandBounds_ = Rect{appIslandX, tbY + 2, appIslandW, height_ - 4};
        startButtonBounds_ = Rect{appIslandBounds_.x + paddingX, appIslandBounds_.y + (height_ - 4 - btnH) / 2, startBtnW, btnH};
        searchButtonBounds_ = Rect{startButtonBounds_.right() + itemGap, startButtonBounds_.y, searchBtnW, btnH};
        taskViewButtonBounds_ = Rect{searchButtonBounds_.right() + itemGap, startButtonBounds_.y, taskViewBtnW, btnH};

        int32_t curX = taskViewButtonBounds_.right() + itemGap;
        for (auto& task : tasks_) {
            task.bounds = Rect{curX, startButtonBounds_.y, taskItemW, btnH};
            curX += taskItemW + itemGap;
        }
    } else {
        // Classic Edge-to-Edge dock
        appIslandBounds_ = Rect{0, tbY, static_cast<int32_t>(screenWidth_), height_};
        trayIslandBounds_ = Rect{0, 0, 0, 0};

        startButtonBounds_ = Rect{8, tbY + 4, 78, btnH};
        searchButtonBounds_ = Rect{startButtonBounds_.right() + 6, tbY + 4, 38, btnH};
        taskViewButtonBounds_ = Rect{searchButtonBounds_.right() + 6, tbY + 4, 38, btnH};
        int32_t curX = taskViewButtonBounds_.right() + 8;
        const int32_t trayWidth = tray_.preferredWidth();
        const int32_t maxTaskX = static_cast<int32_t>(screenWidth_) - trayWidth - 16;
        const int32_t itemWidth = 140;

        for (auto& task : tasks_) {
            if (curX + itemWidth > maxTaskX) break;
            task.bounds = Rect{curX, tbY + 4, itemWidth, btnH};
            curX += itemWidth + 6;
        }
    }
}

void Taskbar::pinApp(std::string appId, std::string title, IconId iconId, std::string glyph) {
    for (auto& task : tasks_) {
        if (task.appId == appId) {
            task.isPinned = true;
            if (task.title.empty()) task.title = std::move(title);
            task.iconId = iconId;
            if (!glyph.empty()) task.iconGlyph = std::move(glyph);
            recalculateLayout();
            return;
        }
    }

    tasks_.push_back(TaskItem{
        .appId = std::move(appId),
        .windowId = 0,
        .title = std::move(title),
        .iconGlyph = std::move(glyph),
        .iconId = iconId,
        .isPinned = true,
        .isRunning = false,
        .isActive = false,
        .isMinimized = false,
        .bounds = Rect{0, 0, 0, 0}
    });

    recalculateLayout();
}

void Taskbar::unpinApp(std::string_view appId) {
    for (auto it = tasks_.begin(); it != tasks_.end(); ++it) {
        if (it->appId == appId) {
            if (it->isRunning && it->windowId != 0) {
                it->isPinned = false;
            } else {
                tasks_.erase(it);
            }
            recalculateLayout();
            return;
        }
    }
}

bool Taskbar::isAppPinned(std::string_view appId) const noexcept {
    for (const auto& task : tasks_) {
        if (task.appId == appId && task.isPinned) {
            return true;
        }
    }
    return false;
}

const TaskItem* Taskbar::findTaskByAppId(std::string_view appId) const noexcept {
    for (const auto& task : tasks_) {
        if (task.appId == appId) {
            return &task;
        }
    }
    return nullptr;
}

const TaskItem* Taskbar::findTaskByWindowId(uint32_t windowId) const noexcept {
    for (const auto& task : tasks_) {
        if (task.windowId == windowId && windowId != 0) {
            return &task;
        }
    }
    return nullptr;
}

void Taskbar::openContextMenu(Point pt, int32_t taskIndex) {
    contextMenu_.isOpen = true;
    contextMenu_.position = pt;
    contextMenu_.hoveredIndex = -1;
    contextMenu_.targetTaskIndex = taskIndex;
    contextMenu_.items.clear();

    if (taskIndex >= 0 && taskIndex < static_cast<int32_t>(tasks_.size())) {
        const auto& task = tasks_[static_cast<size_t>(taskIndex)];
        contextMenu_.targetAppId = task.appId;
        contextMenu_.targetWindowId = task.windowId;

        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "new_window",
            .label = "New Window",
            .iconId = IconId::MediaPlay
        });

        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "sep1",
            .label = "",
            .iconId = IconId::FileGeneric,
            .isSeparator = true
        });

        if (task.isPinned) {
            contextMenu_.items.push_back(TaskbarContextMenuItem{
                .id = "unpin",
                .label = "Unpin from taskbar",
                .iconId = IconId::Delete
            });
        } else {
            contextMenu_.items.push_back(TaskbarContextMenuItem{
                .id = "pin",
                .label = "Pin to taskbar",
                .iconId = IconId::StartPrism
            });
        }

        if (task.isRunning && task.windowId != 0) {
            contextMenu_.items.push_back(TaskbarContextMenuItem{
                .id = "sep2",
                .label = "",
                .iconId = IconId::FileGeneric,
                .isSeparator = true
            });
            contextMenu_.items.push_back(TaskbarContextMenuItem{
                .id = "close_window",
                .label = "Close window",
                .iconId = IconId::Delete
            });
        }
    } else {
        contextMenu_.targetAppId.clear();
        contextMenu_.targetWindowId = 0;

        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "taskmgr",
            .label = "Task Manager",
            .iconId = IconId::TaskManager
        });
        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "settings",
            .label = "Taskbar Settings",
            .iconId = IconId::Settings
        });
        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "sep1",
            .label = "",
            .iconId = IconId::FileGeneric,
            .isSeparator = true
        });
        contextMenu_.items.push_back(TaskbarContextMenuItem{
            .id = "show_desktop",
            .label = "Show Desktop",
            .iconId = IconId::Desktop
        });
    }

    const int32_t menuW = 180;
    int32_t menuH = 12;
    for (const auto& it : contextMenu_.items) {
        menuH += it.isSeparator ? 6 : 26;
    }

    int32_t mx = pt.x;
    int32_t my = pt.y - menuH - 4;
    if (mx + menuW > static_cast<int32_t>(screenWidth_) - 8) {
        mx = static_cast<int32_t>(screenWidth_) - menuW - 8;
    }
    if (mx < 8) mx = 8;
    if (my < 8) my = 8;

    contextMenu_.bounds = Rect{mx, my, menuW, menuH};
}

void Taskbar::closeContextMenu() noexcept {
    contextMenu_.isOpen = false;
    contextMenu_.hoveredIndex = -1;
    contextMenu_.targetTaskIndex = -1;
    contextMenu_.targetAppId.clear();
    contextMenu_.targetWindowId = 0;
}

void Taskbar::renderContextMenu(Surface& surface) const {
    if (!contextMenu_.isOpen) return;

    const auto& palette = ThemeManager::instance().palette();
    surface.drawDropShadow(contextMenu_.bounds, 12, 0.50f);
    surface.applyAcrylicTint(contextMenu_.bounds, palette.taskbarIslandBg, 8);
    surface.drawRoundedRect(contextMenu_.bounds, 8, palette.taskbarIslandBorder, false);

    int32_t itemY = contextMenu_.bounds.y + 6;
    for (size_t i = 0; i < contextMenu_.items.size(); ++i) {
        auto& item = const_cast<TaskbarContextMenuItem&>(contextMenu_.items[i]);
        if (item.isSeparator) {
            item.bounds = Rect{contextMenu_.bounds.x + 8, itemY + 2, contextMenu_.bounds.width - 16, 1};
            surface.fillRect(item.bounds, palette.startCardBorder);
            itemY += 6;
        } else {
            item.bounds = Rect{contextMenu_.bounds.x + 4, itemY, contextMenu_.bounds.width - 8, 24};
            const bool isHovered = (static_cast<int32_t>(i) == contextMenu_.hoveredIndex);
            if (isHovered) {
                surface.drawRoundedRect(item.bounds, 4, palette.taskbarItemHover, true);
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

void Taskbar::addOrUpdateTask(uint32_t windowId, std::string title, std::string glyph, bool active, bool minimized, std::optional<IconId> iconId, std::optional<std::string> appId) {
    IconId resolvedIcon = iconId.value_or(IconId::Terminal);
    if (!iconId) {
        if (glyph == "[E]") resolvedIcon = IconId::FileExplorer;
        else if (glyph == ">_") resolvedIcon = IconId::Terminal;
        else if (glyph == "[T]") resolvedIcon = IconId::TaskManager;
        else if (glyph == "[S]") resolvedIcon = IconId::SentinelSec;
        else if (glyph == "[P]") resolvedIcon = IconId::StartPrism;
        else if (glyph == "[*]") resolvedIcon = IconId::Settings;
        else if (glyph == "[N]") resolvedIcon = IconId::NetBirdMesh;
        else resolvedIcon = IconId::FileGeneric;
    }

    std::string resolvedAppId = appId.value_or("");
    if (resolvedAppId.empty()) {
        if (resolvedIcon == IconId::FileExplorer || glyph == "[E]" || title.find("File Explorer") != std::string::npos) {
            resolvedAppId = "explorer";
        } else if (resolvedIcon == IconId::Terminal || glyph == ">_" || title.find("Command Prompt") != std::string::npos) {
            resolvedAppId = "cmd";
        } else if (resolvedIcon == IconId::TaskManager || glyph == "[T]" || title.find("Task Manager") != std::string::npos) {
            resolvedAppId = "taskmgr";
        } else if (resolvedIcon == IconId::Settings || glyph == "[*]" || title.find("Settings") != std::string::npos) {
            resolvedAppId = "settings";
        } else if (resolvedIcon == IconId::AppHub || glyph == "[HUB]" || title.find("App Hub") != std::string::npos) {
            resolvedAppId = "app_hub";
        } else if (resolvedIcon == IconId::SentinelSec || glyph == "[S]" || title.find("Sentinel") != std::string::npos) {
            resolvedAppId = "sentinel";
        }
    }

    // 1. Check if windowId is already tracked
    for (auto& task : tasks_) {
        if (task.windowId == windowId && windowId != 0) {
            task.title = std::move(title);
            task.iconGlyph = std::move(glyph);
            task.iconId = resolvedIcon;
            task.isActive = active;
            task.isMinimized = minimized;
            task.isRunning = true;
            if (task.appId.empty() && !resolvedAppId.empty()) {
                task.appId = resolvedAppId;
            }
            recalculateLayout();
            return;
        }
    }

    // 2. Check if an unlaunched pinned task matches resolvedAppId
    if (!resolvedAppId.empty()) {
        for (auto& task : tasks_) {
            if (task.isPinned && !task.isRunning && task.appId == resolvedAppId) {
                task.windowId = windowId;
                task.title = std::move(title);
                task.iconGlyph = std::move(glyph);
                task.iconId = resolvedIcon;
                task.isActive = active;
                task.isMinimized = minimized;
                task.isRunning = true;
                recalculateLayout();
                return;
            }
        }
    }

    // 3. Otherwise add as a new running task
    tasks_.push_back(TaskItem{
        .appId = resolvedAppId,
        .windowId = windowId,
        .title = std::move(title),
        .iconGlyph = std::move(glyph),
        .iconId = resolvedIcon,
        .isPinned = false,
        .isRunning = true,
        .isActive = active,
        .isMinimized = minimized,
        .bounds = Rect{0, 0, 0, 0}
    });

    recalculateLayout();
}

void Taskbar::removeTask(uint32_t windowId) {
    for (auto it = tasks_.begin(); it != tasks_.end(); ++it) {
        if (it->windowId == windowId && windowId != 0) {
            if (it->isPinned) {
                it->windowId = 0;
                it->isRunning = false;
                it->isActive = false;
                it->isMinimized = false;
            } else {
                tasks_.erase(it);
            }
            break;
        }
    }
    recalculateLayout();
}

void Taskbar::setActiveTask(uint32_t windowId) {
    for (auto& task : tasks_) {
        task.isActive = (task.windowId != 0 && task.windowId == windowId);
    }
}

Rect Taskbar::hoverPreviewBounds(uint32_t windowId) const noexcept {
    for (const auto& task : tasks_) {
        if (task.windowId == windowId && !task.bounds.empty()) {
            constexpr int32_t CARD_W = 200;
            constexpr int32_t CARD_H = 150;
            int32_t cx = task.bounds.centerX() - CARD_W / 2;
            cx = std::clamp(cx, 10, static_cast<int32_t>(screenWidth_) - CARD_W - 10);
            int32_t cy = task.bounds.y - CARD_H - 8;
            return Rect{cx, cy, CARD_W, CARD_H};
        }
    }
    return Rect{};
}

Rect Taskbar::hoverPreviewCloseButtonBounds(uint32_t windowId) const noexcept {
    const Rect pb = hoverPreviewBounds(windowId);
    if (pb.empty()) return Rect{};
    return Rect{pb.right() - 22, pb.y + 4, 18, 18};
}

void Taskbar::onMouseMove(Point pt) {
    currentMousePos_ = pt;
    isStartButtonHovered_ = startButtonBounds_.contains(pt);
    isSearchHovered_ = searchButtonBounds_.contains(pt);
    isTaskViewHovered_ = taskViewButtonBounds_.contains(pt);

    // Hit test context menu if open
    if (contextMenu_.isOpen) {
        contextMenu_.hoveredIndex = -1;
        if (contextMenu_.bounds.contains(pt)) {
            for (size_t i = 0; i < contextMenu_.items.size(); ++i) {
                if (contextMenu_.items[i].bounds.contains(pt) && !contextMenu_.items[i].isSeparator) {
                    contextMenu_.hoveredIndex = static_cast<int32_t>(i);
                    break;
                }
            }
            return;
        }
    }

    // Keep preview open if mouse navigates into the floating preview card
    if (hoveredTaskWindowId_ >= 0) {
        const Rect prevCard = hoverPreviewBounds(static_cast<uint32_t>(hoveredTaskWindowId_));
        if (prevCard.contains(pt)) {
            tray_.onMouseMove(pt);
            return;
        }
    }

    hoveredTaskWindowId_ = -1;
    for (const auto& task : tasks_) {
        if (task.bounds.contains(pt)) {
            if (task.isRunning && task.windowId != 0) {
                hoveredTaskWindowId_ = static_cast<int32_t>(task.windowId);
            }
            break;
        }
    }

    tray_.onMouseMove(pt);
}

void Taskbar::onMouseDown(Point pt, MouseButton button) {
    // 1. Context menu handling
    if (contextMenu_.isOpen) {
        if (contextMenu_.bounds.contains(pt)) {
            if (button == MouseButton::Left) {
                for (const auto& item : contextMenu_.items) {
                    if (item.bounds.contains(pt) && !item.isSeparator) {
                        const std::string action = item.id;
                        const std::string tApp = contextMenu_.targetAppId;
                        const uint32_t tWin = contextMenu_.targetWindowId;
                        closeContextMenu();
                        if (contextMenuActionCallback_) {
                            contextMenuActionCallback_(action, tApp, tWin);
                        }
                        return;
                    }
                }
            }
            return;
        }
        closeContextMenu();
    }

    // 2. Right-Click handling
    if (button == MouseButton::Right) {
        for (size_t i = 0; i < tasks_.size(); ++i) {
            if (tasks_[i].bounds.contains(pt)) {
                openContextMenu(pt, static_cast<int32_t>(i));
                return;
            }
        }
        if (bounds().contains(pt) || appIslandBounds_.contains(pt) || trayIslandBounds_.contains(pt)) {
            openContextMenu(pt, -1);
            return;
        }
        return;
    }

    if (button != MouseButton::Left) return;

    if (hoveredTaskWindowId_ >= 0) {
        const uint32_t hwId = static_cast<uint32_t>(hoveredTaskWindowId_);
        const Rect closeBtn = hoverPreviewCloseButtonBounds(hwId);
        if (closeBtn.contains(pt)) {
            if (previewCloseCallback_) {
                previewCloseCallback_(hwId);
            }
            hoveredTaskWindowId_ = -1;
            return;
        }
        const Rect prevCard = hoverPreviewBounds(hwId);
        if (prevCard.contains(pt)) {
            if (taskClickCallback_) {
                taskClickCallback_(hwId);
            }
            hoveredTaskWindowId_ = -1;
            return;
        }
    }

    if (startButtonBounds_.contains(pt)) {
        if (startClickCallback_) {
            startClickCallback_();
        }
        return;
    }

    if (searchButtonBounds_.contains(pt)) {
        if (searchClickCallback_) {
            searchClickCallback_();
        }
        return;
    }

    if (taskViewButtonBounds_.contains(pt)) {
        if (taskViewClickCallback_) {
            taskViewClickCallback_();
        }
        return;
    }

    for (const auto& task : tasks_) {
        if (task.bounds.contains(pt)) {
            if (task.isRunning && task.windowId != 0) {
                if (taskClickCallback_) {
                    taskClickCallback_(task.windowId);
                }
            } else if (task.isPinned && !task.isRunning) {
                if (appLaunchCallback_) {
                    appLaunchCallback_(task.appId);
                }
            }
            return;
        }
    }

    if (style_ == TaskbarStyle::FloatingIsland) {
        if (trayIslandBounds_.contains(pt)) {
            tray_.onMouseDown(pt, button);
            if (trayClickCallback_) {
                trayClickCallback_();
            }
            return;
        }
    } else {
        const int32_t trayWidth = tray_.preferredWidth();
        const Rect trayRect{static_cast<int32_t>(screenWidth_) - trayWidth - 8, bounds().y + 4, trayWidth, height_ - 8};
        if (trayRect.contains(pt)) {
            tray_.onMouseDown(pt, button);
            if (trayClickCallback_) {
                trayClickCallback_();
            }
            return;
        }
    }
}

void Taskbar::render(Surface& surface) {
    const auto& palette = ThemeManager::instance().palette();
    const auto& metrics = ThemeManager::instance().metrics();

    if (style_ == TaskbarStyle::FloatingIsland) {
        // Drop shadow for floating islands
        surface.drawDropShadow(appIslandBounds_, metrics.shadowRadius, 0.40f);
        surface.drawDropShadow(trayIslandBounds_, metrics.shadowRadius, 0.40f);

        // App Island container with translucent Mica Acrylic sub-surface blur
        surface.applyAcrylicTint(appIslandBounds_, palette.taskbarIslandBg, 8);
        surface.drawRoundedRect(appIslandBounds_, metrics.taskbarIslandRadius, palette.taskbarIslandBorder, false);

        // Tray Island container with translucent Mica Acrylic sub-surface blur
        surface.applyAcrylicTint(trayIslandBounds_, palette.taskbarIslandBg, 8);
        surface.drawRoundedRect(trayIslandBounds_, metrics.taskbarIslandRadius, palette.taskbarIslandBorder, false);

        // 1. Modern Mica Prism Start Button
        Color startBg = isStartButtonHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(startButtonBounds_, 8, startBg, true);
        if (isStartButtonHovered_) {
            surface.drawRoundedRect(startButtonBounds_, 8, palette.prismAccent, false);
        }

        // Procedural Vector Prism Start Emblem (Mica Crystal)
        surface.drawPrismLogo(
            Point{startButtonBounds_.center().x, startButtonBounds_.center().y},
            11,
            palette.prismAccent,
            palette.prismFacetDark,
            palette.prismFacetLight
        );

        // Search Button (Universal Search Hub)
        Color searchBg = isSearchHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(searchButtonBounds_, 8, searchBg, true);
        if (isSearchHovered_) {
            surface.drawRoundedRect(searchButtonBounds_, 8, palette.accentColor, false);
        }
        IconRenderer::draw(surface, IconId::Search, Point{searchButtonBounds_.centerX() - 8, searchButtonBounds_.centerY() - 8}, 16,
                           isSearchHovered_ ? std::make_optional(palette.accentColor) : std::nullopt);

        // Task View Button (Virtual Desktops)
        Color taskViewBg = isTaskViewHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(taskViewButtonBounds_, 8, taskViewBg, true);
        if (isTaskViewHovered_) {
            surface.drawRoundedRect(taskViewButtonBounds_, 8, palette.accentColor, false);
        }
        const int32_t tvCenterX = taskViewButtonBounds_.centerX();
        const int32_t tvCenterY = taskViewButtonBounds_.centerY();
        surface.drawRoundedRect(Rect{tvCenterX - 7, tvCenterY - 6, 11, 9}, 2, palette.textSecondary, false);
        surface.drawRoundedRect(Rect{tvCenterX - 3, tvCenterY - 3, 11, 9}, 2, palette.accentColor, false);

        // 2. Running & Pinned Task Items (Modern Centered Pill Icons)
        for (const auto& task : tasks_) {
            if (task.bounds.empty()) continue;

            Color itemBg = palette.taskbarItemBg;
            if (task.isActive) {
                itemBg = palette.taskbarItemActive;
            } else if (task.bounds.contains(currentMousePos_) || static_cast<int32_t>(task.windowId) == hoveredTaskWindowId_) {
                itemBg = palette.taskbarItemHover;
            }

            surface.drawRoundedRect(task.bounds, 8, itemBg, true);

            // Draw procedural vector icon from Sovereign IconPack
            const Rect iconRect{task.bounds.x + (task.bounds.width - 24) / 2, task.bounds.y + (task.bounds.height - 24) / 2, 24, 24};
            IconRenderer::draw(surface, task.iconId, iconRect);

            // Active / Running underline indicator
            if (task.isRunning) {
                if (task.isActive) {
                    Rect indicator{task.bounds.x + 10, task.bounds.bottom() - 3, task.bounds.width - 20, 2};
                    surface.drawRoundedRect(indicator, 1, palette.taskbarItemIndicator, true);
                } else if (!task.isMinimized) {
                    Rect indicator{task.bounds.x + (task.bounds.width / 2) - 3, task.bounds.bottom() - 3, 6, 2};
                    surface.drawRoundedRect(indicator, 1, palette.textSecondary, true);
                } else {
                    Rect indicator{task.bounds.x + (task.bounds.width / 2) - 2, task.bounds.bottom() - 3, 4, 2};
                    surface.drawRoundedRect(indicator, 1, palette.textSecondary, true);
                }
            }
        }

        // 3. Render System Tray inside Tray Island
        const Rect innerTrayRect{trayIslandBounds_.x + 10, trayIslandBounds_.y + 2, trayIslandBounds_.width - 20, trayIslandBounds_.height - 4};
        tray_.render(surface, innerTrayRect);

    } else {
        // Classic Edge-to-Edge dock
        const Rect tbRect = bounds();
        surface.fillRect(tbRect, palette.taskbarBg);
        surface.fillRect(Rect{0, tbRect.y, tbRect.width, 1}, palette.taskbarBorderTop);

        Color startBg = isStartButtonHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(startButtonBounds_, 6, startBg, true);
        if (isStartButtonHovered_) {
            surface.drawRoundedRect(startButtonBounds_, 6, palette.accentColor, false);
        }
        surface.drawString(startButtonBounds_.x + 12, startButtonBounds_.y + 14, "MICA", palette.accentColor, 1);

        Color searchBg = isSearchHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(searchButtonBounds_, 6, searchBg, true);
        if (isSearchHovered_) {
            surface.drawRoundedRect(searchButtonBounds_, 6, palette.accentColor, false);
        }
        IconRenderer::draw(surface, IconId::Search, Point{searchButtonBounds_.centerX() - 8, searchButtonBounds_.centerY() - 8}, 16,
                           isSearchHovered_ ? std::make_optional(palette.accentColor) : std::nullopt);

        Color taskViewBg = isTaskViewHovered_ ? palette.taskbarItemHover : palette.taskbarItemBg;
        surface.drawRoundedRect(taskViewButtonBounds_, 6, taskViewBg, true);
        if (isTaskViewHovered_) {
            surface.drawRoundedRect(taskViewButtonBounds_, 6, palette.accentColor, false);
        }
        const int32_t tvCenterX = taskViewButtonBounds_.centerX();
        const int32_t tvCenterY = taskViewButtonBounds_.centerY();
        surface.drawRoundedRect(Rect{tvCenterX - 7, tvCenterY - 6, 11, 9}, 2, palette.textSecondary, false);
        surface.drawRoundedRect(Rect{tvCenterX - 3, tvCenterY - 3, 11, 9}, 2, palette.accentColor, false);

        for (const auto& task : tasks_) {
            if (task.bounds.empty()) continue;
            Color itemBg = task.isActive ? palette.taskbarItemActive : ((task.bounds.contains(currentMousePos_) || static_cast<int32_t>(task.windowId) == hoveredTaskWindowId_) ? palette.taskbarItemHover : palette.taskbarItemBg);
            surface.drawRoundedRect(task.bounds, 6, itemBg, true);
            IconRenderer::draw(surface, task.iconId, Point{task.bounds.x + 8, task.bounds.y + (task.bounds.height - 18) / 2}, 18);

            std::string dispTitle = task.title.empty() ? task.appId : task.title;
            if (dispTitle.size() > 14) dispTitle = dispTitle.substr(0, 12) + "..";
            surface.drawString(task.bounds.x + 32, task.bounds.y + 12, dispTitle, palette.textPrimary, 1);

            if (task.isRunning) {
                if (task.isActive) {
                    surface.fillRect(Rect{task.bounds.x + 16, task.bounds.bottom() - 3, task.bounds.width - 32, 2}, palette.taskbarItemIndicator);
                } else {
                    surface.fillRect(Rect{task.bounds.x + (task.bounds.width / 2) - 3, task.bounds.bottom() - 3, 6, 2}, palette.textSecondary);
                }
            }
        }

        const int32_t trayWidth = tray_.preferredWidth();
        const Rect trayRect{static_cast<int32_t>(screenWidth_) - trayWidth - 8, tbRect.y + 4, trayWidth, height_ - 8};
        tray_.render(surface, trayRect);
    }

    // 4. Render Live Hover Preview Card if hovering a task
    if (hoveredTaskWindowId_ >= 0) {
        renderHoverPreview(surface);
    }

    // 5. Render Context Menu if open
    if (contextMenu_.isOpen) {
        renderContextMenu(surface);
    }
}

void Taskbar::renderHoverPreview(Surface& surface, const Surface* previewSurface) const {
    if (hoveredTaskWindowId_ < 0) return;

    const uint32_t hwId = static_cast<uint32_t>(hoveredTaskWindowId_);
    const TaskItem* targetTask = nullptr;
    for (const auto& task : tasks_) {
        if (task.windowId == hwId) {
            targetTask = &task;
            break;
        }
    }
    if (!targetTask) return;

    const Rect card = hoverPreviewBounds(hwId);
    if (card.empty()) return;

    const auto& palette = ThemeManager::instance().palette();

    // 1. Drop shadow for floating preview card
    surface.drawDropShadow(card, 16, 0.45f);

    // 2. Translucent Mica Acrylic Container
    surface.applyAcrylicTint(card, palette.taskbarIslandBg, 8);
    surface.drawRoundedRect(card, 10, palette.taskbarIslandBorder, false);

    // 3. Header Strip (App Icon + Window Title)
    const Rect iconRect{card.x + 8, card.y + 5, 16, 16};
    IconRenderer::draw(surface, targetTask->iconId, iconRect, palette.accentColor);

    std::string dispTitle = targetTask->title;
    if (dispTitle.size() > 16) {
        dispTitle = dispTitle.substr(0, 14) + "..";
    }
    surface.drawString(card.x + 30, card.y + 9, dispTitle, palette.textPrimary, 1);

    // 4. Close Button [x]
    const Rect closeBtn = hoverPreviewCloseButtonBounds(hwId);
    surface.drawRoundedRect(closeBtn, 4, Color::fromRgba(180, 40, 50, 160), true);
    const int32_t cx1 = closeBtn.x + 5;
    const int32_t cy1 = closeBtn.y + 5;
    const int32_t span = closeBtn.width - 10;
    for (int32_t i = 0; i < span; ++i) {
        surface.putPixel(cx1 + i, cy1 + i, Color::fromHex(0xFFFFFF));
        surface.putPixel(cx1 + span - 1 - i, cy1 + i, Color::fromHex(0xFFFFFF));
    }

    // 5. Downscaled Live Preview Content Box
    const Rect previewBox{card.x + 8, card.y + 26, card.width - 16, card.height - 34};
    surface.fillRect(previewBox, Color::fromRgba(8, 12, 18, 255));
    surface.drawRoundedRect(previewBox, 4, Color::fromRgba(35, 48, 70, 180), false);

    const Surface* srcSurf = previewSurface;
    if (!srcSurf && previewProvider_) {
        srcSurf = previewProvider_(hwId);
    }

    if (srcSurf && srcSurf->width() > 0 && srcSurf->height() > 0) {
        surface.blitScaled(*srcSurf,
                           Rect{0, 0, static_cast<int32_t>(srcSurf->width()), static_cast<int32_t>(srcSurf->height())},
                           previewBox.inflate(-2, -2));
    } else {
        IconRenderer::draw(surface, targetTask->iconId,
                           Rect{previewBox.centerX() - 14, previewBox.centerY() - 14, 28, 28},
                           Color::fromRgba(70, 95, 130, 200));
    }
}

} // namespace surshell
