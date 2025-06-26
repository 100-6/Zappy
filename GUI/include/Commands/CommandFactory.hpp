#pragma once
#include "Interfaces/ICommandFactory.hpp"
#include <unordered_map>
#include <functional>

namespace zappy::commands {
    class CommandFactory : public interfaces::ICommandFactory {
    public:
        CommandFactory();
        
        std::unique_ptr<interfaces::ICommand> create_command(const std::string& message) override;
        
    private:
        using CommandCreator = std::function<std::unique_ptr<interfaces::ICommand>(const std::vector<std::string>&)>;
        
        std::vector<std::string> tokenize(const std::string& message) const;
        std::unique_ptr<interfaces::ICommand> create_msz_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_bct_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_mct_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pnw_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_ppo_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_plv_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pin_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pic_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pie_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_enw_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pdi_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_edi_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_ebo_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pbc_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_pex_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_tna_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_sgt_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_sst_command(const std::vector<std::string>& tokens);
        std::unique_ptr<interfaces::ICommand> create_seg_command(const std::vector<std::string>& tokens);
        
        
        core::Direction parse_orientation(const std::string& orientation_str);
        
        std::unordered_map<std::string, CommandCreator> command_creators_;
    };
}