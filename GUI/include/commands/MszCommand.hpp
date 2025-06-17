#pragma once

#include "core/ICommand.hpp"
#include <string>

namespace zappy::commands {
    /// Commande pour définir la taille de la grille
    class MszCommand final : public core::ICommand {
    public:
        MszCommand(int width, int height);
        
        // ICommand interface
        void execute(rendering::IRenderer& renderer) override;
        std::string get_type() const override;
        bool is_valid() const override;
        
        // Getters
        constexpr int get_width() const noexcept { return width_; }
        constexpr int get_height() const noexcept { return height_; }
        
        // Constants
        static constexpr const char* TYPE = "msz";
        static constexpr int MIN_SIZE = 1;
        static constexpr int MAX_SIZE = 1000;
        
    private:
        int width_;
        int height_;
    };
}