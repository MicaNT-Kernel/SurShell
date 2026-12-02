// ============================================================================
// SurShell: Sovereign Clean-Room Modern ISO C++23 Desktop Shell for MicaNT
// (src/window_manager.cpp)
// ============================================================================

#include "surshell/window_manager.hpp"
#include "surshell/theme.hpp"
#include "surshell/icons.hpp"

namespace surshell {

namespace {
constexpr int32_t kMaxClientSurfaceDim = 4096;

int32_t clampSurfaceDim(int64_t v) noexcept {
    return static_cast<int32_t>(std::clamp<int64_t>(v, 10, kMaxClientSurfaceDim));
}
} // namespace

Rect WindowFrame::captionBounds() const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    return Rect{currentBounds.x, currentBounds.y, std::max(0, currentBounds.width), metrics.captionHeight};
}

Rect WindowFrame::minButtonBounds() const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    return Rect{satSub32(currentBounds.right(), 96), satAdd32(currentBounds.y, 4), 28, std::max(0, metrics.captionHeight - 8)};
}

Rect WindowFrame::maxButtonBounds() const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    return Rect{satSub32(currentBounds.right(), 64), satAdd32(currentBounds.y, 4), 28, std::max(0, metrics.captionHeight - 8)};
}

Rect WindowFrame::closeButtonBounds() const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    return Rect{satSub32(currentBounds.right(), 32), satAdd32(currentBounds.y, 4), 28, std::max(0, metrics.captionHeight - 8)};
}

Rect WindowFrame::clientAreaBounds() const noexcept {
    const auto& metrics = ThemeManager::instance().metrics();
    const int64_t b = static_cast<int64_t>(metrics.windowBorderWidth);
    const int64_t cw = std::max<int64_t>(0, static_cast<int64_t>(currentBounds.width) - (b * 2));
    const int64_t ch = std::max<int64_t>(0, static_cast<int64_t>(currentBounds.height) - static_cast<int64_t>(metrics.captionHeight) - b);
    return Rect{
        satAdd32(currentBounds.x, metrics.windowBorderWidth),
        satAdd32(currentBounds.y, metrics.captionHeight),
        clampToInt32(cw),
        clampToInt32(ch)
    };
}

HitTestResult WindowFrame::hitTest(Point pt) const noexcept {
    if (!isVisible || state == WindowState::Minimized) return HitTestResult::None;
    if (!currentBounds.contains(pt)) return HitTestResult::None;

    if (closeButtonBounds().contains(pt)) return HitTestResult::CloseButton;
    if (maxButtonBounds().contains(pt)) return HitTestResult::MaxButton;
    if (minButtonBounds().contains(pt)) return HitTestResult::MinButton;

    // Resizing borders (only in Normal state, using int64_t to prevent INT32_MIN/MAX overflow UB)
    if (state == WindowState::Normal) {
        constexpr int64_t BORDER_RESIZE = 5;
        const int64_t px = static_cast<int64_t>(pt.x);
        const int64_t py = static_cast<int64_t>(pt.y);
        const bool onLeft = (px <= static_cast<int64_t>(currentBounds.x) + BORDER_RESIZE);
        const bool onRight = (px >= currentBounds.right64() - BORDER_RESIZE);
        const bool onTop = (py <= static_cast<int64_t>(currentBounds.y) + BORDER_RESIZE);
        const bool onBottom = (py >= currentBounds.bottom64() - BORDER_RESIZE);

        if (onTop && onLeft) return HitTestResult::BorderTopLeft;
        if (onTop && onRight) return HitTestResult::BorderTopRight;
        if (onBottom && onLeft) return HitTestResult::BorderBottomLeft;
        if (onBottom && onRight) return HitTestResult::BorderBottomRight;
        if (onLeft) return HitTestResult::BorderLeft;
        if (onRight) return HitTestResult::BorderRight;
        if (onTop) return HitTestResult::BorderTop;
        if (onBottom) return HitTestResult::BorderBottom;
    }

    if (captionBounds().contains(pt)) return HitTestResult::Caption;
    return HitTestResult::Client;
}

// ============================================================================
// WindowManager Implementation
// ============================================================================

WindowManager::WindowManager(uint32_t screenWidth, uint32_t screenHeight, int32_t taskbarHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight), taskbarHeight_(taskbarHeight) {}

void WindowManager::setScreenSize(uint32_t width, uint32_t height, int32_t taskbarHeight) {
    screenWidth_ = width;
    screenHeight_ = height;
    taskbarHeight_ = taskbarHeight;

    // Snapshot window IDs and states so re-entrant callbacks inside snapWindow cannot invalidate iterators
    std::vector<std::pair<uint32_t, WindowState>> snapTargets;
    snapTargets.reserve(windows_.size());
    for (auto& win : windows_) {
        if (win->state == WindowState::Maximized) {
            win->currentBounds = availableWorkspace();
        } else if (win->state != WindowState::Normal && win->state != WindowState::Minimized) {
            snapTargets.emplace_back(win->id, win->state);
        }
    }
    for (const auto& [wid, st] : snapTargets) {
        snapWindow(wid, st, false);
    }
}

Rect WindowManager::availableWorkspace() const noexcept {
    const int64_t sw = std::min<int64_t>(static_cast<int64_t>(screenWidth_), std::numeric_limits<int32_t>::max());
    const int64_t sh = std::min<int64_t>(static_cast<int64_t>(screenHeight_), std::numeric_limits<int32_t>::max());
    const int64_t tb = std::clamp<int64_t>(taskbarHeight_, 0, sh);
    return Rect{0, 0, static_cast<int32_t>(std::max<int64_t>(0, sw)), static_cast<int32_t>(std::max<int64_t>(0, sh - tb))};
}

uint32_t WindowManager::createWindow(std::string title, Rect bounds, std::string glyph, IconId iconId) {
    const uint32_t id = nextWindowId_++;
    auto win = std::make_unique<WindowFrame>();
    win->id = id;
    win->title = std::move(title);
    win->iconGlyph = std::move(glyph);
    win->iconId = iconId;
    win->normalBounds = bounds;
    win->currentBounds = bounds;
    win->state = WindowState::Normal;
    win->isActive = true;
    win->isVisible = true;

    const auto& metrics = ThemeManager::instance().metrics();
    const int32_t clientW = clampSurfaceDim(static_cast<int64_t>(bounds.width) - static_cast<int64_t>(metrics.windowBorderWidth) * 2);
    const int32_t clientH = clampSurfaceDim(static_cast<int64_t>(bounds.height) - static_cast<int64_t>(metrics.captionHeight) - static_cast<int64_t>(metrics.windowBorderWidth));
    win->clientSurface.resize(static_cast<uint32_t>(clientW), static_cast<uint32_t>(clientH), Color{10, 14, 22, 255});

    windows_.push_back(std::move(win));
    setWindowActive(id);

    return id;
}

void WindowManager::closeWindow(uint32_t windowId) {
    const size_t removed = std::erase_if(windows_, [&](const std::unique_ptr<WindowFrame>& w) { return w->id == windowId; });
    if (removed == 0) return;

    if (snapFlyoutWindowId_ == windowId) {
        hideSnapFlyout();
    }
    if (interactingWindowId_ == windowId) {
        isDragging_ = false;
        isResizing_ = false;
        interactingWindowId_ = 0;
        resizeEdge_ = HitTestResult::None;
        activeSnapPreview_.reset();
        pendingSnapState_.reset();
    }
    std::erase_if(snapAssistCards_, [&](const SnapAssistCard& c) { return c.windowId == windowId; });
    if (snapAssistCards_.empty()) {
        isSnapAssistActive_ = false;
    }
    std::erase(shakeMinimizedWindows_, windowId);

    if (closedCb_) {
        closedCb_(windowId);
    }

    // Activate the top remaining visible window (or back window if all minimized)
    if (!windows_.empty()) {
        uint32_t nextFocus = windows_.back()->id;
        for (auto it = windows_.rbegin(); it != windows_.rend(); ++it) {
            if ((*it)->isVisible && (*it)->state != WindowState::Minimized) {
                nextFocus = (*it)->id;
                break;
            }
        }
        setWindowActive(nextFocus);
    } else {
        activeWindowId_.reset();
    }
}

WindowFrame* WindowManager::findWindow(uint32_t windowId) noexcept {
    for (auto& win : windows_) {
        if (win->id == windowId) return win.get();
    }
    return nullptr;
}

const WindowFrame* WindowManager::findWindow(uint32_t windowId) const noexcept {
    for (const auto& win : windows_) {
        if (win->id == windowId) return win.get();
    }
    return nullptr;
}

void WindowManager::bringToFront(uint32_t windowId) {
    auto it = std::find_if(windows_.begin(), windows_.end(), [&](const std::unique_ptr<WindowFrame>& w) {
        return w->id == windowId;
    });

    if (it != windows_.end() && it != windows_.end() - 1) {
        auto win = std::move(*it);
        windows_.erase(it);
        windows_.push_back(std::move(win));
    }
}

void WindowManager::setWindowActive(uint32_t windowId) {
    if (!findWindow(windowId)) return;

    activeWindowId_ = windowId;
    bringToFront(windowId);

    // Snapshot callback notifications so re-entrant callbacks cannot invalidate windows_ iterators
    struct StateNotify { uint32_t id; WindowState state; bool active; };
    std::vector<StateNotify> notifications;
    notifications.reserve(windows_.size());
    for (auto& win : windows_) {
        const bool active = (win->id == windowId);
        win->isActive = active;
        if (stateChangedCb_) {
            notifications.push_back(StateNotify{win->id, win->state, active});
        }
    }
    if (stateChangedCb_) {
        for (const auto& n : notifications) {
            stateChangedCb_(n.id, n.state, n.active);
        }
    }
}

void WindowManager::setWindowState(uint32_t windowId, WindowState state) {
    auto* win = findWindow(windowId);
    if (!win) return;

    win->state = state;
    if (state == WindowState::Normal) {
        win->currentBounds = win->normalBounds;
        win->isVisible = true;
    } else if (state == WindowState::Minimized) {
        win->isVisible = false;
        win->isActive = false;
    } else if (state == WindowState::Maximized) {
        win->currentBounds = availableWorkspace();
        win->isVisible = true;
    }

    if (state != WindowState::Minimized) {
        const Rect cab = win->clientAreaBounds();
        if (cab.width > 0 && cab.height > 0) {
            const uint32_t targetW = static_cast<uint32_t>(clampSurfaceDim(cab.width));
            const uint32_t targetH = static_cast<uint32_t>(clampSurfaceDim(cab.height));
            if (win->clientSurface.width() != targetW || win->clientSurface.height() != targetH) {
                win->clientSurface.resize(targetW, targetH);
                if (win->content) {
                    win->content->render(win->clientSurface);
                }
            }
        }
    }

    if (stateChangedCb_) {
        stateChangedCb_(windowId, state, win->isActive);
    }
}

void WindowManager::toggleMinimize(uint32_t windowId) {
    auto* win = findWindow(windowId);
    if (!win) return;

    if (win->state == WindowState::Minimized) {
        setWindowState(windowId, WindowState::Normal);
        setWindowActive(windowId);
    } else {
        setWindowState(windowId, WindowState::Minimized);
        // Focus top remaining visible window
        for (auto it = windows_.rbegin(); it != windows_.rend(); ++it) {
            if ((*it)->isVisible && (*it)->id != windowId) {
                setWindowActive((*it)->id);
                break;
            }
        }
    }
}

void WindowManager::toggleMaximize(uint32_t windowId) {
    auto* win = findWindow(windowId);
    if (!win) return;

    if (win->state == WindowState::Maximized) {
        setWindowState(windowId, WindowState::Normal);
    } else {
        setWindowState(windowId, WindowState::Maximized);
    }
}

void WindowManager::snapWindow(uint32_t windowId, WindowState snapState, bool triggerSnapAssist) {
    auto* win = findWindow(windowId);
    if (!win) return;

    const Rect ws = availableWorkspace();
    const int32_t halfWidth = ws.width / 2;
    const int32_t halfHeight = ws.height / 2;

    win->state = snapState;
    win->isVisible = true;

    const int32_t priW = static_cast<int32_t>((static_cast<int64_t>(ws.width) * 2) / 3);
    switch (snapState) {
        case WindowState::SnappedLeft:
            win->currentBounds = Rect{ws.x, ws.y, halfWidth, ws.height};
            break;
        case WindowState::SnappedRight:
            win->currentBounds = Rect{satAdd32(ws.x, halfWidth), ws.y, halfWidth, ws.height};
            break;
        case WindowState::SnappedPriorityLeft: // 67% left
            win->currentBounds = Rect{ws.x, ws.y, priW, ws.height};
            break;
        case WindowState::SnappedSidebarRight: // 33% right
            win->currentBounds = Rect{satAdd32(ws.x, priW), ws.y, std::max(0, ws.width - priW), ws.height};
            break;
        case WindowState::SnappedTopLeft:
            win->currentBounds = Rect{ws.x, ws.y, halfWidth, halfHeight};
            break;
        case WindowState::SnappedTopRight:
            win->currentBounds = Rect{satAdd32(ws.x, halfWidth), ws.y, halfWidth, halfHeight};
            break;
        case WindowState::SnappedBottomLeft:
            win->currentBounds = Rect{ws.x, satAdd32(ws.y, halfHeight), halfWidth, halfHeight};
            break;
        case WindowState::SnappedBottomRight:
            win->currentBounds = Rect{satAdd32(ws.x, halfWidth), satAdd32(ws.y, halfHeight), halfWidth, halfHeight};
            break;
        default:
            break;
    }

    const Rect cab = win->clientAreaBounds();
    if (cab.width > 0 && cab.height > 0) {
        const uint32_t targetW = static_cast<uint32_t>(clampSurfaceDim(cab.width));
        const uint32_t targetH = static_cast<uint32_t>(clampSurfaceDim(cab.height));
        if (win->clientSurface.width() != targetW || win->clientSurface.height() != targetH) {
            win->clientSurface.resize(targetW, targetH);
            if (win->content) {
                win->content->render(win->clientSurface);
            }
        }
    }

    if (stateChangedCb_) {
        stateChangedCb_(windowId, win->state, win->isActive);
    }

    // Trigger Snap Assist when snapped to Left or Right (if not already choosing companion)
    if (triggerSnapAssist && !isSnapAssistActive_) {
        if (snapState == WindowState::SnappedLeft) {
            showSnapAssist(WindowState::SnappedRight);
        } else if (snapState == WindowState::SnappedRight) {
            showSnapAssist(WindowState::SnappedLeft);
        }
    }
}

void WindowManager::showSnapAssist(WindowState companionSlot) {
    snapAssistCards_.clear();
    snapAssistTargetSlot_ = companionSlot;

    const Rect ws = availableWorkspace();
    const int32_t halfWidth = ws.width / 2;

    if (companionSlot == WindowState::SnappedRight) {
        snapAssistBounds_ = Rect{ws.x + halfWidth, ws.y, halfWidth, ws.height};
    } else if (companionSlot == WindowState::SnappedLeft) {
        snapAssistBounds_ = Rect{ws.x, ws.y, halfWidth, ws.height};
    } else {
        snapAssistBounds_ = Rect{ws.x + halfWidth, ws.y, halfWidth, ws.height};
    }

    uint32_t activeId = activeWindowId_.value_or(0);
    std::vector<WindowFrame*> candidates;
    for (const auto& win : windows_) {
        if (win->id != activeId && win->state != WindowState::SnappedLeft && win->state != WindowState::SnappedRight) {
            candidates.push_back(win.get());
        }
    }

    if (candidates.empty()) {
        isSnapAssistActive_ = false;
        return;
    }

    isSnapAssistActive_ = true;

    const int32_t cardW = (std::min)(220, (snapAssistBounds_.width - 64) / 2);
    const int32_t cardH = 130;
    const int32_t startX = snapAssistBounds_.x + 24;
    const int32_t startY = snapAssistBounds_.y + 54;
    const int32_t spacingX = 16;
    const int32_t spacingY = 16;

    for (size_t i = 0; i < candidates.size(); ++i) {
        int32_t col = static_cast<int32_t>(i % 2);
        int32_t row = static_cast<int32_t>(i / 2);
        Rect cBounds{startX + col * (cardW + spacingX), startY + row * (cardH + spacingY), cardW, cardH};

        SnapAssistCard card;
        card.windowId = candidates[i]->id;
        card.title = candidates[i]->title;
        card.iconGlyph = candidates[i]->iconGlyph;
        card.iconId = candidates[i]->iconId;
        card.bounds = cBounds;
        card.isHovered = false;
        snapAssistCards_.push_back(std::move(card));
    }
}

void WindowManager::hideSnapAssist() noexcept {
    isSnapAssistActive_ = false;
    snapAssistCards_.clear();
}

bool WindowManager::snapWindowKeyboard(uint32_t windowId, KeyCode arrowKey) {
    auto* win = findWindow(windowId);
    if (!win) return false;

    if (arrowKey == KeyCode::Left) {
        if (win->state == WindowState::SnappedRight) {
            setWindowState(windowId, WindowState::Normal);
        } else if (win->state == WindowState::SnappedLeft) {
            snapWindow(windowId, WindowState::SnappedTopLeft);
        } else {
            snapWindow(windowId, WindowState::SnappedLeft);
        }
        return true;
    }

    if (arrowKey == KeyCode::Right) {
        if (win->state == WindowState::SnappedLeft) {
            setWindowState(windowId, WindowState::Normal);
        } else if (win->state == WindowState::SnappedRight) {
            snapWindow(windowId, WindowState::SnappedTopRight);
        } else {
            snapWindow(windowId, WindowState::SnappedRight);
        }
        return true;
    }

    if (arrowKey == KeyCode::Up) {
        if (win->state == WindowState::SnappedBottomLeft) {
            snapWindow(windowId, WindowState::SnappedTopLeft);
        } else if (win->state == WindowState::SnappedBottomRight) {
            snapWindow(windowId, WindowState::SnappedTopRight);
        } else {
            setWindowState(windowId, WindowState::Maximized);
            hideSnapAssist();
        }
        return true;
    }

    if (arrowKey == KeyCode::Down) {
        if (win->state == WindowState::Maximized) {
            setWindowState(windowId, WindowState::Normal);
        } else if (win->state == WindowState::SnappedTopLeft) {
            snapWindow(windowId, WindowState::SnappedBottomLeft);
        } else if (win->state == WindowState::SnappedTopRight) {
            snapWindow(windowId, WindowState::SnappedBottomRight);
        } else if (win->state == WindowState::SnappedLeft || win->state == WindowState::SnappedRight) {
            setWindowState(windowId, WindowState::Normal);
        } else {
            setWindowState(windowId, WindowState::Minimized);
        }
        hideSnapAssist();
        return true;
    }

    return false;
}

void WindowManager::triggerAeroShake(uint32_t activeWinId) {
    auto* activeWin = findWindow(activeWinId);
    if (!activeWin) return;

    struct ShakeNotify { uint32_t id; WindowState state; bool active; };
    std::vector<ShakeNotify> notifications;

    if (shakeMinimizedWindows_.empty()) {
        for (auto& win : windows_) {
            if (win->id != activeWinId && win->isVisible && win->state != WindowState::Minimized) {
                shakeMinimizedWindows_.push_back(win->id);
                win->state = WindowState::Minimized;
                win->isVisible = false;
                win->isActive = false;
                if (stateChangedCb_) {
                    notifications.push_back(ShakeNotify{win->id, win->state, false});
                }
            }
        }
    } else {
        auto toRestore = std::move(shakeMinimizedWindows_);
        shakeMinimizedWindows_.clear();
        for (uint32_t wid : toRestore) {
            auto* win = findWindow(wid);
            if (win) {
                win->state = WindowState::Normal;
                win->isVisible = true;
                if (stateChangedCb_) {
                    notifications.push_back(ShakeNotify{win->id, win->state, win->isActive});
                }
            }
        }
    }

    if (stateChangedCb_) {
        for (const auto& n : notifications) {
            stateChangedCb_(n.id, n.state, n.active);
        }
    }
}

void WindowManager::showSnapFlyout(uint32_t windowId, Point triggerPt) {
    snapFlyoutWindowId_ = windowId;
    isSnapFlyoutVisible_ = true;
    buildSnapZones(triggerPt);
}

void WindowManager::hideSnapFlyout() noexcept {
    isSnapFlyoutVisible_ = false;
    snapFlyoutWindowId_ = 0;
    snapZones_.clear();
}

void WindowManager::buildSnapZones(Point anchor) {
    snapZones_.clear();
    const int32_t flyoutW = 280;
    const int32_t flyoutH = 110;
    snapFlyoutBounds_ = Rect{satSub32(anchor.x, flyoutW / 2), anchor.y, flyoutW, flyoutH};

    const Rect ws = availableWorkspace();
    if (snapFlyoutBounds_.right64() > ws.right64() - 8) {
        snapFlyoutBounds_.x = clampToInt32(ws.right64() - flyoutW - 8);
    }
    if (snapFlyoutBounds_.x < satAdd32(ws.x, 8)) {
        snapFlyoutBounds_.x = satAdd32(ws.x, 8);
    }

    // Card 1: 50 / 50 Split
    const int32_t card1X = snapFlyoutBounds_.x + 12;
    const int32_t cardY = snapFlyoutBounds_.y + 26;
    const int32_t cardW = 76;
    const int32_t cardH = 68;

    snapZones_.push_back(SnapZone{
        .bounds = Rect{card1X, cardY, cardW / 2 - 1, cardH},
        .targetState = WindowState::SnappedLeft,
        .isHovered = false
    });
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card1X + cardW / 2 + 1, cardY, cardW / 2 - 1, cardH},
        .targetState = WindowState::SnappedRight,
        .isHovered = false
    });

    // Card 2: 67 / 33 Priority Split
    const int32_t card2X = card1X + cardW + 14;
    const int32_t priW = cardW * 2 / 3;
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card2X, cardY, priW - 1, cardH},
        .targetState = WindowState::SnappedPriorityLeft,
        .isHovered = false
    });
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card2X + priW + 1, cardY, cardW - priW - 1, cardH},
        .targetState = WindowState::SnappedSidebarRight,
        .isHovered = false
    });

    // Card 3: 2x2 4-Quadrant Quad
    const int32_t card3X = card2X + cardW + 14;
    const int32_t qW = cardW / 2 - 1;
    const int32_t qH = cardH / 2 - 1;
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card3X, cardY, qW, qH},
        .targetState = WindowState::SnappedTopLeft,
        .isHovered = false
    });
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card3X + qW + 2, cardY, qW, qH},
        .targetState = WindowState::SnappedTopRight,
        .isHovered = false
    });
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card3X, cardY + qH + 2, qW, qH},
        .targetState = WindowState::SnappedBottomLeft,
        .isHovered = false
    });
    snapZones_.push_back(SnapZone{
        .bounds = Rect{card3X + qW + 2, cardY + qH + 2, qW, qH},
        .targetState = WindowState::SnappedBottomRight,
        .isHovered = false
    });
}

bool WindowManager::onMouseDown(Point pt, MouseButton button) {
    if (button != MouseButton::Left && button != MouseButton::Right) return false;

    // Check click on Snap Assist HUD
    if (isSnapAssistActive_) {
        if (snapAssistBounds_.contains(pt)) {
            for (const auto& card : snapAssistCards_) {
                if (card.bounds.contains(pt)) {
                    const uint32_t chosenId = card.windowId;
                    const auto slot = snapAssistTargetSlot_;
                    hideSnapAssist();
                    snapWindow(chosenId, slot, /*triggerSnapAssist=*/false);
                    setWindowActive(chosenId);
                    return true;
                }
            }
            hideSnapAssist();
            return true;
        } else {
            hideSnapAssist();
        }
    }

    // Check click on Snap Flyout
    if (isSnapFlyoutVisible_) {
        if (snapFlyoutBounds_.contains(pt)) {
            for (const auto& zone : snapZones_) {
                if (zone.bounds.contains(pt)) {
                    snapWindow(snapFlyoutWindowId_, zone.targetState);
                    hideSnapFlyout();
                    return true;
                }
            }
            return true;
        } else {
            hideSnapFlyout();
        }
    }

    // Iterate in reverse Z-order (top to bottom)
    for (auto it = windows_.rbegin(); it != windows_.rend(); ++it) {
        auto& win = *it;
        if (!win->isVisible) continue;

        HitTestResult hit = win->hitTest(pt);
        if (hit == HitTestResult::None) continue;

        const uint32_t targetId = win->id;
        setWindowActive(targetId);
        auto* targetWin = findWindow(targetId);
        if (!targetWin) return true;

        if (button == MouseButton::Left) {
            if (hit == HitTestResult::CloseButton) {
                closeWindow(targetId);
                return true;
            } else if (hit == HitTestResult::MinButton) {
                toggleMinimize(targetId);
                return true;
            } else if (hit == HitTestResult::MaxButton) {
                toggleMaximize(targetId);
                return true;
            } else if (hit == HitTestResult::Caption) {
                isDragging_ = true;
                interactingWindowId_ = targetId;
                dragStartMouse_ = pt;
                dragStartWindowBounds_ = targetWin->currentBounds;
                shakeTracker_ = MouseShakeTracker{ .lastX = pt.x, .lastDirection = 0, .reversalCount = 0 };
                return true;
            } else if (hit >= HitTestResult::BorderLeft && hit <= HitTestResult::BorderBottomRight) {
                isResizing_ = true;
                interactingWindowId_ = targetId;
                resizeEdge_ = hit;
                dragStartMouse_ = pt;
                dragStartWindowBounds_ = targetWin->currentBounds;
                return true;
            }
        }

        if (hit == HitTestResult::Client) {
            if (targetWin->content) {
                const Rect cab = targetWin->clientAreaBounds();
                const Point localPt{satSub32(pt.x, cab.x), satSub32(pt.y, cab.y)};
                if (targetWin->content->onMouseDown(localPt, button)) {
                    targetWin->content->render(targetWin->clientSurface);
                }
            }
            return true;
        }
        return true;
    }
    return false;
}

bool WindowManager::onMouseMove(Point pt) {
    // Snap Assist hover handling
    if (isSnapAssistActive_ && snapAssistBounds_.contains(pt)) {
        for (auto& card : snapAssistCards_) {
            card.isHovered = card.bounds.contains(pt);
        }
    }

    // Snap Flyout hover handling
    if (isSnapFlyoutVisible_) {
        if (snapFlyoutBounds_.contains(pt)) {
            for (auto& zone : snapZones_) {
                zone.isHovered = zone.bounds.contains(pt);
            }
            return true;
        } else if (!snapFlyoutBounds_.inflate(30, 30).contains(pt)) {
            hideSnapFlyout();
        }
    } else {
        // Check hover over Maximize button of top active window
        if (activeWindowId_) {
            auto* activeWin = findWindow(*activeWindowId_);
            if (activeWin && activeWin->isVisible && activeWin->maxButtonBounds().contains(pt)) {
                showSnapFlyout(activeWin->id, Point{activeWin->maxButtonBounds().center().x, activeWin->maxButtonBounds().bottom() + 4});
            }
        }
    }

    if (isDragging_) {
        auto* win = findWindow(interactingWindowId_);
        if (win) {
            // Live mouse shake detection for Sovereign Aero Shake (int64_t prevents INT32_MIN abs/sub UB)
            const int64_t deltaX64 = static_cast<int64_t>(pt.x) - static_cast<int64_t>(shakeTracker_.lastX);
            if (deltaX64 > 20 || deltaX64 < -20) {
                const int32_t dir = (deltaX64 > 0) ? 1 : -1;
                if (shakeTracker_.lastDirection != 0 && dir != shakeTracker_.lastDirection) {
                    shakeTracker_.reversalCount++;
                    if (shakeTracker_.reversalCount >= 3) {
                        triggerAeroShake(interactingWindowId_);
                        shakeTracker_.reversalCount = 0;
                    }
                }
                shakeTracker_.lastDirection = dir;
                shakeTracker_.lastX = pt.x;
            }

            // Re-lookup in case triggerAeroShake callback modified windows_
            win = findWindow(interactingWindowId_);
            if (!win) {
                isDragging_ = false;
                interactingWindowId_ = 0;
                return true;
            }

            const int64_t dx64 = static_cast<int64_t>(pt.x) - static_cast<int64_t>(dragStartMouse_.x);
            const int64_t dy64 = static_cast<int64_t>(pt.y) - static_cast<int64_t>(dragStartMouse_.y);

            if (win->state != WindowState::Normal) {
                win->state = WindowState::Normal;
                win->currentBounds.width = win->normalBounds.width;
                win->currentBounds.height = win->normalBounds.height;
            }

            win->currentBounds.x = clampToInt32(static_cast<int64_t>(dragStartWindowBounds_.x) + dx64);
            win->currentBounds.y = clampToInt32(static_cast<int64_t>(dragStartWindowBounds_.y) + dy64);
            win->normalBounds = win->currentBounds;

            // Live Aero Snap Docking Silhouette Check
            const Rect ws = availableWorkspace();
            const int32_t halfW = ws.width / 2;
            const int32_t halfH = ws.height / 2;
            const int64_t edgeThreshold = 12;
            const int64_t cornerThreshold = 36;
            const int64_t px64 = static_cast<int64_t>(pt.x);
            const int64_t py64 = static_cast<int64_t>(pt.y);
            const int64_t screenW64 = static_cast<int64_t>(ws.width);
            const int64_t wsBottom64 = ws.bottom64();

            if (px64 <= cornerThreshold && py64 <= cornerThreshold) {
                activeSnapPreview_ = Rect{ws.x, ws.y, halfW, halfH};
                pendingSnapState_ = WindowState::SnappedTopLeft;
            } else if (px64 >= screenW64 - cornerThreshold && py64 <= cornerThreshold) {
                activeSnapPreview_ = Rect{satAdd32(ws.x, halfW), ws.y, halfW, halfH};
                pendingSnapState_ = WindowState::SnappedTopRight;
            } else if (px64 <= cornerThreshold && py64 >= wsBottom64 - cornerThreshold) {
                activeSnapPreview_ = Rect{ws.x, satAdd32(ws.y, halfH), halfW, halfH};
                pendingSnapState_ = WindowState::SnappedBottomLeft;
            } else if (px64 >= screenW64 - cornerThreshold && py64 >= wsBottom64 - cornerThreshold) {
                activeSnapPreview_ = Rect{satAdd32(ws.x, halfW), satAdd32(ws.y, halfH), halfW, halfH};
                pendingSnapState_ = WindowState::SnappedBottomRight;
            } else if (py64 <= edgeThreshold) {
                activeSnapPreview_ = ws;
                pendingSnapState_ = WindowState::Maximized;
            } else if (px64 <= edgeThreshold) {
                activeSnapPreview_ = Rect{ws.x, ws.y, halfW, ws.height};
                pendingSnapState_ = WindowState::SnappedLeft;
            } else if (px64 >= screenW64 - edgeThreshold) {
                activeSnapPreview_ = Rect{satAdd32(ws.x, halfW), ws.y, halfW, ws.height};
                pendingSnapState_ = WindowState::SnappedRight;
            } else {
                activeSnapPreview_.reset();
                pendingSnapState_.reset();
            }
        }
        return true;
    }

    if (isResizing_) {
        auto* win = findWindow(interactingWindowId_);
        if (win) {
            const int64_t dx64 = static_cast<int64_t>(pt.x) - static_cast<int64_t>(dragStartMouse_.x);
            const int64_t dy64 = static_cast<int64_t>(pt.y) - static_cast<int64_t>(dragStartMouse_.y);
            Rect nb = dragStartWindowBounds_;
            const int64_t startRight = dragStartWindowBounds_.right64();
            const int64_t startBottom = dragStartWindowBounds_.bottom64();

            switch (resizeEdge_) {
                case HitTestResult::BorderRight:
                    nb.width = clampToInt32(std::max<int64_t>(200, static_cast<int64_t>(dragStartWindowBounds_.width) + dx64));
                    break;
                case HitTestResult::BorderBottom:
                    nb.height = clampToInt32(std::max<int64_t>(120, static_cast<int64_t>(dragStartWindowBounds_.height) + dy64));
                    break;
                case HitTestResult::BorderLeft: {
                    const int64_t nx = std::min<int64_t>(startRight - 200, static_cast<int64_t>(dragStartWindowBounds_.x) + dx64);
                    nb.x = clampToInt32(nx);
                    nb.width = clampToInt32(std::max<int64_t>(200, startRight - nx));
                    break;
                }
                case HitTestResult::BorderTop: {
                    const int64_t ny = std::min<int64_t>(startBottom - 120, static_cast<int64_t>(dragStartWindowBounds_.y) + dy64);
                    nb.y = clampToInt32(ny);
                    nb.height = clampToInt32(std::max<int64_t>(120, startBottom - ny));
                    break;
                }
                case HitTestResult::BorderBottomRight:
                    nb.width = clampToInt32(std::max<int64_t>(200, static_cast<int64_t>(dragStartWindowBounds_.width) + dx64));
                    nb.height = clampToInt32(std::max<int64_t>(120, static_cast<int64_t>(dragStartWindowBounds_.height) + dy64));
                    break;
                default:
                    break;
            }

            win->currentBounds = nb;
            win->normalBounds = nb;

            // Resize client surface safely with bounded upper dimension cap
            const Rect cab = win->clientAreaBounds();
            if (cab.width > 0 && cab.height > 0) {
                const uint32_t targetW = static_cast<uint32_t>(clampSurfaceDim(cab.width));
                const uint32_t targetH = static_cast<uint32_t>(clampSurfaceDim(cab.height));
                if (win->clientSurface.width() != targetW || win->clientSurface.height() != targetH) {
                    win->clientSurface.resize(targetW, targetH);
                    if (win->content) {
                        win->content->render(win->clientSurface);
                    }
                }
            }
        }
        return true;
    }

    // Forward mouse move to active window content
    if (activeWindowId_) {
        auto* win = findWindow(*activeWindowId_);
        if (win && win->content && win->clientAreaBounds().contains(pt)) {
            const Rect cab = win->clientAreaBounds();
            const Point localPt{satSub32(pt.x, cab.x), satSub32(pt.y, cab.y)};
            if (win->content->onMouseMove(localPt)) {
                win->content->render(win->clientSurface);
            }
        }
    }

    return false;
}

bool WindowManager::onMouseUp(Point pt, MouseButton button) {
    if (button == MouseButton::Left) {
        if (isDragging_ && interactingWindowId_ != 0 && pendingSnapState_.has_value()) {
            if (*pendingSnapState_ == WindowState::Maximized) {
                setWindowState(interactingWindowId_, WindowState::Maximized);
            } else {
                snapWindow(interactingWindowId_, *pendingSnapState_);
            }
        }
        activeSnapPreview_.reset();
        pendingSnapState_.reset();
        isDragging_ = false;
        isResizing_ = false;
        interactingWindowId_ = 0;
        resizeEdge_ = HitTestResult::None;
        shakeTracker_ = MouseShakeTracker{};
    }

    if (activeWindowId_) {
        auto* win = findWindow(*activeWindowId_);
        if (win && win->content && win->clientAreaBounds().contains(pt)) {
            const Rect cab = win->clientAreaBounds();
            const Point localPt{satSub32(pt.x, cab.x), satSub32(pt.y, cab.y)};
            if (win->content->onMouseUp(localPt, button)) {
                win->content->render(win->clientSurface);
                return true;
            }
        }
    }
    return false;
}

bool WindowManager::onDoubleClick(Point pt) {
    for (auto it = windows_.rbegin(); it != windows_.rend(); ++it) {
        auto& win = *it;
        if (!win->isVisible) continue;

        if (win->captionBounds().contains(pt)) {
            toggleMaximize(win->id);
            return true;
        }

        if (win->clientAreaBounds().contains(pt)) {
            const uint32_t targetId = win->id;
            setWindowActive(targetId);
            auto* targetWin = findWindow(targetId);
            if (targetWin && targetWin->content) {
                const Rect cab = targetWin->clientAreaBounds();
                const Point localPt{satSub32(pt.x, cab.x), satSub32(pt.y, cab.y)};
                if (targetWin->content->onDoubleClick(localPt)) {
                    targetWin->content->render(targetWin->clientSurface);
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}

bool WindowManager::onMouseWheel(Point pt, int32_t delta) {
    for (auto it = windows_.rbegin(); it != windows_.rend(); ++it) {
        auto& win = *it;
        if (!win->isVisible) continue;

        if (win->clientAreaBounds().contains(pt)) {
            if (win->content) {
                const Rect cab = win->clientAreaBounds();
                const Point localPt{satSub32(pt.x, cab.x), satSub32(pt.y, cab.y)};
                if (win->content->onMouseWheel(localPt, delta)) {
                    win->content->render(win->clientSurface);
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}

bool WindowManager::onCharInput(char c) {
    if (activeWindowId_) {
        auto* win = findWindow(*activeWindowId_);
        if (win && win->content) {
            if (win->content->onCharInput(c)) {
                win->content->render(win->clientSurface);
                return true;
            }
        }
    }
    return false;
}

bool WindowManager::onKeyDown(KeyCode key, bool ctrl, bool shift, bool alt) {
    if (isSnapAssistActive_ && key == KeyCode::Escape) {
        hideSnapAssist();
        return true;
    }

    if (activeWindowId_) {
        auto* win = findWindow(*activeWindowId_);
        if (win && win->content) {
            if (win->content->onKeyDown(key, ctrl, shift, alt)) {
                win->content->render(win->clientSurface);
                return true;
            }
        }
    }
    return false;
}

void WindowManager::renderSnapFlyout(Surface& surface) {
    const auto& palette = ThemeManager::instance().palette();

    // Drop shadow
    surface.drawDropShadow(snapFlyoutBounds_, 16, 0.50f);

    // Modern rounded container with translucent Mica Acrylic blur
    surface.applyAcrylicTint(snapFlyoutBounds_, palette.snapFlyoutBg, 8);
    surface.drawRoundedRect(snapFlyoutBounds_, 10, palette.snapFlyoutBorder, false);

    // Flyout Header
    surface.drawString(snapFlyoutBounds_.x + 14, snapFlyoutBounds_.y + 8, "SNAP LAYOUTS", palette.accentColor, 1);

    // Render snap layout zones
    for (const auto& zone : snapZones_) {
        Color fillCol = zone.isHovered ? palette.snapZoneHover : palette.snapZoneNormal;
        Color borderCol = zone.isHovered ? palette.snapZoneBorderHover : palette.snapZoneBorder;

        surface.drawRoundedRect(zone.bounds, 4, fillCol, true);
        surface.drawRoundedRect(zone.bounds, 4, borderCol, false);
    }
}

void WindowManager::render(Surface& surface) {
    const auto& palette = ThemeManager::instance().palette();
    const auto& metrics = ThemeManager::instance().metrics();

    // Sovereign Aero Peek: Render all visible windows as translucent glass silhouettes
    if (isAeroPeekActive_) {
        const Rect peekSurfBounds{0, 0, static_cast<int32_t>(surface.width()), static_cast<int32_t>(surface.height())};
        for (const auto& win : windows_) {
            if (!win->isVisible || win->state == WindowState::Minimized) continue;
            const Rect bounds = win->currentBounds;
            if (bounds.empty() || !bounds.inflate(32, 32).intersects(peekSurfBounds)) continue;

            // Translucent glass silhouette
            surface.drawDropShadow(bounds, 14, 0.40f);
            surface.applyAcrylicTint(bounds, Color::fromRgba(255, 255, 255, 25), 6);
            surface.drawRoundedRect(bounds, metrics.windowCornerRadius, Color::fromRgba(0, 212, 255, 140), false);
            if (bounds.width > 2 && bounds.height > 2) {
                surface.drawRoundedRect(bounds.inflate(-1, -1), metrics.windowCornerRadius - 1, Color::fromRgba(255, 255, 255, 45), false);
            }

            // Window caption silhouette
            Rect capRect = win->captionBounds();
            IconRenderer::draw(surface, win->iconId, Rect{satAdd32(capRect.x, 10), satAdd32(capRect.y, (capRect.height - 16) / 2), 16, 16}, Color::fromRgba(0, 212, 255, 200));
            surface.drawString(satAdd32(capRect.x, 32), satAdd32(capRect.y, 10), win->title, Color::fromRgba(255, 255, 255, 180), 1);
        }
        return;
    }

    // Render windows back-to-front
    const Rect surfaceBounds{0, 0, static_cast<int32_t>(surface.width()), static_cast<int32_t>(surface.height())};
    for (const auto& win : windows_) {
        if (!win->isVisible || win->state == WindowState::Minimized) continue;

        const Rect bounds = win->currentBounds;
        if (bounds.empty() || !bounds.inflate(32, 32).intersects(surfaceBounds)) continue;

        // 1. Window Drop Shadow (larger when active)
        const int32_t shadowR = win->isActive ? metrics.shadowRadius + 4 : metrics.shadowRadius;
        const float shadowOp = win->isActive ? metrics.shadowOpacity + 0.1f : metrics.shadowOpacity;
        surface.drawDropShadow(bounds, shadowR, shadowOp);

        // 2. Window Frame Background & Border
        Color frameBg = win->isActive ? palette.windowFrameActiveBg : palette.windowFrameInactiveBg;
        Color frameBorder = win->isActive ? palette.windowBorderActive : palette.windowBorderInactive;

        surface.drawRoundedRect(bounds, metrics.windowCornerRadius, frameBg, true);
        surface.drawRoundedRect(bounds, metrics.windowCornerRadius, frameBorder, false);

        // 3. Window Caption Bar (Active Mica Gradient)
        Rect capRect = win->captionBounds();
        if (win->isActive) {
            surface.drawVerticalGradient(capRect, Color::fromRgba(25, 38, 62, 230), Color::fromRgba(16, 24, 40, 230));
        }

        // Procedural Vector Icon in Caption
        IconRenderer::draw(surface, win->iconId, Rect{satAdd32(capRect.x, 10), satAdd32(capRect.y, (capRect.height - 16) / 2), 16, 16}, palette.accentColor);

        // Window Title
        surface.drawString(satAdd32(capRect.x, 32), satAdd32(capRect.y, 10), win->title, palette.textPrimary, 1);

        // 4. Caption Buttons: Minimize, Maximize, Close
        Rect minBtn = win->minButtonBounds();
        Rect maxBtn = win->maxButtonBounds();
        Rect closeBtn = win->closeButtonBounds();

        // Minimize Button
        surface.drawRoundedRect(minBtn, metrics.buttonCornerRadius, Color::fromRgba(35, 48, 72, 180), true);
        const int32_t minLineY = satAdd32(minBtn.y, minBtn.height / 2 + 2);
        surface.fillRect(Rect{satAdd32(minBtn.x, 8), minLineY, std::max(0, minBtn.width - 16), 2}, palette.textSecondary);

        // Maximize Button
        surface.drawRoundedRect(maxBtn, metrics.buttonCornerRadius, Color::fromRgba(35, 48, 72, 180), true);
        surface.drawRect(Rect{satAdd32(maxBtn.x, 8), satAdd32(maxBtn.y, 7), std::max(0, maxBtn.width - 16), std::max(0, maxBtn.height - 14)}, palette.textSecondary);

        // Close Button
        surface.drawRoundedRect(closeBtn, metrics.buttonCornerRadius, Color::fromRgba(180, 35, 45, 180), true);
        const int32_t cx1 = satAdd32(closeBtn.x, 9);
        const int32_t cy1 = satAdd32(closeBtn.y, 7);
        const int32_t span = std::clamp(std::min(closeBtn.width - 18, closeBtn.height - 14), 0, 32);
        for (int32_t i = 0; i < span; ++i) {
            surface.putPixel(satAdd32(cx1, i), satAdd32(cy1, i), Color::fromHex(0xFFFFFF));
            surface.putPixel(satAdd32(cx1, i + 1), satAdd32(cy1, i), Color::fromHex(0xFFFFFF));
            surface.putPixel(satAdd32(cx1, span - 1 - i), satAdd32(cy1, i), Color::fromHex(0xFFFFFF));
            surface.putPixel(satAdd32(cx1, span - i), satAdd32(cy1, i), Color::fromHex(0xFFFFFF));
        }

        // 5. Client Area
        Rect clientRect = win->clientAreaBounds();
        surface.fillRect(clientRect, palette.windowClientBg);

        // Blit client surface
        surface.blit(win->clientSurface, Rect{0, 0, clientRect.width, clientRect.height}, Point{clientRect.x, clientRect.y});
    }

    // 6. Render Snap Layouts Flyout if active
    if (isSnapFlyoutVisible_) {
        renderSnapFlyout(surface);
    }

    // 7. Render Live Aero Snap Silhouette Preview if active
    if (activeSnapPreview_.has_value()) {
        renderSnapPreview(surface);
    }

    // 8. Render Aero Snap Assist Companion Assistant if active
    if (isSnapAssistActive_) {
        renderSnapAssist(surface);
    }
}

void WindowManager::renderSnapAssist(Surface& surface) {
    if (!isSnapAssistActive_ || snapAssistCards_.empty()) return;
    const auto& palette = ThemeManager::instance().palette();

    // 1. Companion slot acrylic backdrop tint with drop shadow
    surface.drawDropShadow(snapAssistBounds_, 16, 0.45f);
    surface.applyAcrylicTint(snapAssistBounds_, Color::fromRgba(18, 26, 42, 190), 8);
    surface.drawRoundedRect(snapAssistBounds_, 8, Color::fromRgba(0, 212, 255, 70), false);

    // 2. Header text
    surface.drawString(snapAssistBounds_.x + 24, snapAssistBounds_.y + 20, "SELECT A WINDOW TO SNAP", palette.accentColor, 1);

    // 3. Render thumbnail cards
    for (const auto& card : snapAssistCards_) {
        const Rect cb = card.bounds;
        Color cardBg = card.isHovered ? Color::fromRgba(35, 52, 85, 230) : Color::fromRgba(24, 34, 54, 210);
        Color cardBorder = card.isHovered ? palette.accentColor : Color::fromRgba(255, 255, 255, 30);

        surface.drawDropShadow(cb, card.isHovered ? 12 : 6, 0.35f);
        surface.drawRoundedRect(cb, 6, cardBg, true);
        surface.drawRoundedRect(cb, 6, cardBorder, false);

        // Card Header: Icon + Title
        const int32_t headerH = 26;
        Rect iconBox{cb.x + 8, cb.y + 6, 16, 16};
        IconRenderer::draw(surface, card.iconId, iconBox, palette.accentColor);

        std::string dispTitle = card.title;
        if (dispTitle.size() > 18) {
            dispTitle = dispTitle.substr(0, 16) + "..";
        }
        surface.drawString(cb.x + 28, cb.y + 7, dispTitle, palette.textPrimary, 1);

        // Card Thumbnail Preview: Scaled blit of candidate window's clientSurface
        auto* candWin = findWindow(card.windowId);
        if (candWin && candWin->clientSurface.width() > 0 && candWin->clientSurface.height() > 0) {
            const Rect thumbBox{cb.x + 8, cb.y + headerH, cb.width - 16, cb.height - headerH - 8};
            surface.drawRoundedRect(thumbBox, 4, Color::fromRgba(10, 15, 25, 200), true);
            surface.drawRoundedRect(thumbBox, 4, Color::fromRgba(255, 255, 255, 20), false);

            const Rect srcRect{0, 0, static_cast<int32_t>(candWin->clientSurface.width()), static_cast<int32_t>(candWin->clientSurface.height())};
            const Rect dstRect{thumbBox.x + 2, thumbBox.y + 2, thumbBox.width - 4, thumbBox.height - 4};
            surface.blitScaled(candWin->clientSurface, srcRect, dstRect, 240);
        }
    }
}

void WindowManager::renderSnapPreview(Surface& surface) {
    if (!activeSnapPreview_.has_value()) return;
    const Rect r = *activeSnapPreview_;
    const auto& palette = ThemeManager::instance().palette();

    // 1. Semi-translucent frosted acrylic overlay fill
    surface.drawRoundedRect(r, 10, Color::fromRgba(0, 212, 255, 35), true);

    // 2. High-contrast accent stroke and inner glow
    surface.drawRoundedRect(r, 10, palette.accentColor, false);
    if (r.width > 4 && r.height > 4) {
        surface.drawRoundedRect(r.inflate(-1, -1), 9, Color::fromRgba(0, 212, 255, 90), false);
    }

    // 3. Central snap icon indicating docking layout
    const int32_t iconSize = std::min(48, std::min(r.width, r.height) / 3);
    if (iconSize >= 16) {
        const Point iconPt{r.centerX() - iconSize / 2, r.centerY() - iconSize / 2};
        IconRenderer::draw(surface, IconId::TaskView, iconPt, iconSize, palette.accentColor);
    }
}

} // namespace surshell
