#include <cassert>
#include "pc_actions.h"

using namespace nx::plat::pc_actions;

int main() {
    constexpr auto defaults = default_bindings();
    static_assert(defaults[index(Action::Jump)] == 0x20);
    static_assert(defaults[index(Action::Accept)] == 0x0D);
    static_assert(defaults[index(Action::Interact)] == 0x45);
    static_assert(defaults[index(Action::Run)] == 0x10);
    static_assert(defaults[index(Action::Cancel)] == 0x1B);

    ActionMask state = 0;
    assert(set_pressed(state, Action::Jump, true));
    assert(pressed(state, Action::Jump));
    assert(!pressed(state, Action::Run));
    assert(set_pressed(state, Action::Jump, false));
    assert(!pressed(state, Action::Jump));
    assert(set_pressed(state, Action::Run, true));
    assert(pressed(state, Action::Run));
    assert(!set_pressed(state, Action::Count, true));
    assert(!pressed(state, Action::Count));
    return 0;
}
