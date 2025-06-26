#include "Commands/CommandFactory.hpp"
#include "Commands/Map/MapSizeCommand.hpp"
#include "Commands/Map/TileContentCommand.hpp"
#include "Commands/Map/MapContentCommand.hpp"
#include "Commands/Game/PlayerNewCommand.hpp"
#include "Commands/Game/PlayerPositionCommand.hpp"
#include "Commands/Game/PlayerLevelCommand.hpp"
#include "Commands/Game/PlayerInventoryCommand.hpp"
#include "Commands/Game/PlayerIncantationCompleteCommand.hpp"
#include "Commands/Game/PlayerIncantationEndCommand.hpp"
#include "Commands/Game/EggNewCommand.hpp"
#include "Commands/Game/PlayerDeathCommand.hpp"
#include "Commands/Game/EggDeathCommand.hpp"
#include "Commands/Game/EggHatchCommand.hpp"
#include "Commands/Game/PlayerBroadcastCommand.hpp"
#include "Commands/Game/PlayerExpulsionCommand.hpp"
#include "Commands/Handlers/NameOfTeams.hpp"
#include "Commands/Game/TimeUnitRequest.hpp"
#include "Commands/Game/TimeUnitModification.hpp"
#include "Commands/Game/GameEndCommand.hpp"
#include <sstream>
#include <iostream>
#include <cctype>

namespace zappy::commands {
    CommandFactory::CommandFactory() {
        command_creators_["msz"] = [this](const auto& tokens) { return create_msz_command(tokens); };
        command_creators_["bct"] = [this](const auto& tokens) { return create_bct_command(tokens); };
        command_creators_["mct"] = [this](const auto& tokens) { return create_mct_command(tokens); };
        command_creators_["pnw"] = [this](const auto& tokens) { return create_pnw_command(tokens); };
        command_creators_["ppo"] = [this](const auto& tokens) { return create_ppo_command(tokens); };
        command_creators_["plv"] = [this](const auto& tokens) { return create_plv_command(tokens); };
        command_creators_["pin"] = [this](const auto& tokens) { return create_pin_command(tokens); };
        command_creators_["pic"] = [this](const auto& tokens) { return create_pic_command(tokens); };
        command_creators_["pie"] = [this](const auto& tokens) { return create_pie_command(tokens); };
        command_creators_["enw"] = [this](const auto& tokens) { return create_enw_command(tokens); };
        command_creators_["pdi"] = [this](const auto& tokens) { return create_pdi_command(tokens); };
        command_creators_["edi"] = [this](const auto& tokens) { return create_edi_command(tokens); };
        command_creators_["ebo"] = [this](const auto& tokens) { return create_ebo_command(tokens); };
        command_creators_["pbc"] = [this](const auto& tokens) { return create_pbc_command(tokens); };
        command_creators_["pex"] = [this](const auto& tokens) { return create_pex_command(tokens); };
        command_creators_["tna"] = [this](const auto& tokens) { return create_tna_command(tokens); };
        command_creators_["sgt"] = [this](const auto& tokens) { return create_sgt_command(tokens); };
        command_creators_["sst"] = [this](const auto& tokens) { return create_sst_command(tokens); };
        command_creators_["seg"] = [this](const auto& tokens) { return create_seg_command(tokens); };
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_command(const std::string& message) {
        auto tokens = tokenize(message);
        if (tokens.empty()) {
            return nullptr;
        }
        
        const auto& command_type = tokens[0];
        auto it = command_creators_.find(command_type);
        if (it != command_creators_.end()) {
            return it->second(tokens);
        }
        
        return nullptr;
    }
    
    std::vector<std::string> CommandFactory::tokenize(const std::string& message) const {
        std::vector<std::string> tokens;
        std::istringstream iss(message);
        std::string token;
        
        while (iss >> token) {
            tokens.push_back(token);
        }
        
        return tokens;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_msz_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 3) {
            try {
                int width = std::stoi(tokens[1]);
                int height = std::stoi(tokens[2]);
                return std::make_unique<MapSizeCommand>(width, height);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing msz command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_sgt_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                int time = std::stoi(tokens[1]);
                return std::make_unique<TimeUnitRequest>(time);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing sgt command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_mct_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 1) {
            return std::make_unique<MapContentCommand>();
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_bct_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 10) {
            try {
                int x = std::stoi(tokens[1]);
                int y = std::stoi(tokens[2]);
                std::array<int, 7> resources;
                for (int i = 0; i < 7; ++i) {
                    resources[i] = std::stoi(tokens[3 + i]);
                }
                return std::make_unique<TileContentCommand>(x, y, resources);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing bct command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pnw_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 7) {
            try {
                auto id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                int x = std::stoi(tokens[2]);
                int y = std::stoi(tokens[3]);
                auto orientation = parse_orientation(tokens[4]);
                int level = std::stoi(tokens[5]);
                core::TeamName team = tokens[6];
                
                return std::make_unique<PlayerNewCommand>(id, x, y, orientation, level, team);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pnw command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_ppo_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 5) {
            try {
                auto id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                int x = std::stoi(tokens[2]);
                int y = std::stoi(tokens[3]);
                auto orientation = parse_orientation(tokens[4]);
                
                return std::make_unique<PlayerPositionCommand>(id, x, y, orientation);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing ppo command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_plv_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                
                if (tokens.size() >= 3) {
                    int level = std::stoi(tokens[2]);
                    return std::make_unique<PlayerLevelCommand>(id, level);
                } else {
                    return std::make_unique<PlayerLevelCommand>(id, 1);
                }
            } catch (const std::exception& e) {
                std::cerr << "Error parsing plv command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pin_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                
                if (tokens.size() >= 11) {
                    int x = std::stoi(tokens[2]);
                    int y = std::stoi(tokens[3]);
                    std::array<int, 7> inventory;
                    for (int i = 0; i < 7; ++i) {
                        inventory[i] = std::stoi(tokens[4 + i]);
                    }
                    return std::make_unique<PlayerInventoryCommand>(id, x, y, inventory);
                } else {
                    std::array<int, 7> empty_inventory = {0, 0, 0, 0, 0, 0, 0};
                    return std::make_unique<PlayerInventoryCommand>(id, 0, 0, empty_inventory);
                }
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pin command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pic_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 4) {
            try {
                int x = std::stoi(tokens[1]);
                int y = std::stoi(tokens[2]);
                int level = std::stoi(tokens[3]);
                
                std::vector<core::PlayerId> player_ids;
                
                
                for (size_t i = 4; i < tokens.size(); ++i) {
                    if (tokens[i].size() > 1 && tokens[i][0] == '#') {
                        try {
                            auto player_id = static_cast<core::PlayerId>(std::stoul(tokens[i].substr(1)));
                            player_ids.push_back(player_id);
                        } catch (const std::exception& e) {
                            std::cerr << "Error parsing player ID in pic command: " << e.what() << std::endl;
                        }
                    }
                }
                
                return std::make_unique<PlayerIncantationCompleteCommand>(x, y, level, player_ids);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pic command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pie_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 4) {
            try {
                int x = std::stoi(tokens[1]);
                int y = std::stoi(tokens[2]);
                int result = std::stoi(tokens[3]);
                
                return std::make_unique<PlayerIncantationEndCommand>(x, y, result);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pie command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_enw_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 5) {
            try {
                auto egg_id = static_cast<core::EggId>(std::stoul(tokens[1].substr(1)));
                auto player_id = static_cast<core::PlayerId>(std::stoul(tokens[2].substr(1)));
                int x = std::stoi(tokens[3]);
                int y = std::stoi(tokens[4]);
                return std::make_unique<EggNewCommand>(egg_id, player_id, x, y);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing enw command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_tna_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            std::string team_name = tokens[1];
            return std::make_unique<NameOfTeams>(team_name);
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_sst_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                int time = std::stoi(tokens[1]);
                return std::make_unique<TimeUnitModification>(time);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing sst command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pdi_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto player_id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                return std::make_unique<PlayerDeathCommand>(player_id);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pdi command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_edi_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto egg_id = static_cast<core::EggId>(std::stoul(tokens[1].substr(1)));
                return std::make_unique<EggDeathCommand>(egg_id);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing edi command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }

    std::unique_ptr<interfaces::ICommand> CommandFactory::create_ebo_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto egg_id = static_cast<core::EggId>(std::stoul(tokens[1].substr(1)));
                return std::make_unique<EggHatchCommand>(egg_id);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing ebo command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pbc_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 3) {
            try {
                auto player_id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                
                
                std::string message;
                for (size_t i = 2; i < tokens.size(); ++i) {
                    if (i > 2) message += " ";
                    message += tokens[i];
                }
                
                return std::make_unique<PlayerBroadcastCommand>(player_id, message);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pbc command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_pex_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            try {
                auto ejector_player_id = static_cast<core::PlayerId>(std::stoul(tokens[1].substr(1)));
                return std::make_unique<PlayerExpulsionCommand>(ejector_player_id);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing pex command: " << e.what() << std::endl;
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<interfaces::ICommand> CommandFactory::create_seg_command(const std::vector<std::string>& tokens) {
        if (tokens.size() >= 2) {
            const core::TeamName& winning_team = tokens[1];
            return std::make_unique<GameEndCommand>(winning_team);
        }
        return nullptr;
    }

    core::Direction CommandFactory::parse_orientation(const std::string& orientation_str) {
        
        if (orientation_str.length() == 1 && std::isdigit(orientation_str[0])) {
            int orientation_int = std::stoi(orientation_str);
            if (orientation_int >= 1 && orientation_int <= 4) {
                return static_cast<core::Direction>(orientation_int);
            }
        }
        
        
        if (orientation_str.length() == 1) {
            char orientation_char = orientation_str[0];
            switch (orientation_char) {
                case 'N':
                    return core::Direction::North;
                case 'E':
                    return core::Direction::East;
                case 'S':
                    return core::Direction::South;
                case 'O':
                    return core::Direction::West;
                default:
                    break;
            }
        }
        
        throw std::invalid_argument("Invalid orientation: " + orientation_str);
    }
}
