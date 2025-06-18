#include "Graphics/Input/MenuState.hpp"

namespace zappy::graphics {
    MenuState::MenuState() 
        : menu_open_(false), show_keybinds_(false), keybinds_just_opened_(false),
          debug_infos_enabled_(false), quit_requested_(false), escape_key_pressed_last_frame_(false),
          time_unit_editing_(false) {
    }
} 