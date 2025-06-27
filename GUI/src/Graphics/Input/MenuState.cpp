#include "Graphics/Input/MenuState.hpp"

namespace zappy::graphics {
    MenuState::MenuState() 
        : menu_open_(false), show_keybinds_(false), keybinds_just_opened_(false),
          debug_infos_enabled_(false), quit_requested_(false), escape_key_pressed_last_frame_(false),
          time_unit_editing_(false), clan_display_enabled_(true), resources_display_enabled_(true),
          game_stats_display_enabled_(true), numbers_displayed_(true), camera_locked_(false),
          show_player_list_(false), player_list_just_opened_(false), trees_enabled_(true), 
          hitboxes_enabled_(false), grass_enabled_(true), mode_2d_enabled_(false) {
    }
} 