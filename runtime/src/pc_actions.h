// Semantic PC actions for Super Mario Bros. Wonder.
// These actions are intentionally separate from Nintendo's 16 Npad buttons.
// The game-facing adapter will translate them only after each game's action
// mapping has been verified against Wonder's input logic.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace nx::plat::pc_actions {

enum class Action : size_t {
    Jump,
    Accept,
    Interact,
    Run,
    Cancel,
    Count,
};

constexpr size_t kActionCount = static_cast<size_t>(Action::Count);

// Windows virtual-key values. Kept as integers so this header stays portable
// and can be tested without including windows.h.
constexpr std::array<int, kActionCount> kDefaultKeys = {
    0x20, // VK_SPACE
    0x0D, // VK_RETURN
    0x45, // E
    0x10, // VK_SHIFT
    0x1B, // VK_ESCAPE
};

using KeyBindings = std::array<int, kActionCount>;
using ActionMask = uint32_t;

constexpr size_t index(Action action) {
    return static_cast<size_t>(action);
}

constexpr bool valid(Action action) {
    return index(action) < kActionCount;
}

constexpr ActionMask bit(Action action) {
    return valid(action) ? (ActionMask{1} << index(action)) : ActionMask{0};
}

constexpr bool pressed(ActionMask state, Action action) {
    return (state & bit(action)) != 0;
}

constexpr bool set_pressed(ActionMask& state, Action action, bool down) {
    if (!valid(action)) return false;
    if (down) state |= bit(action);
    else state &= ~bit(action);
    return true;
}

constexpr KeyBindings default_bindings() {
    return kDefaultKeys;
}

} // namespace nx::plat::pc_actions
