#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>

namespace clange_me {

// Creates the one and only copy of the mod
ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod() : mSelf(*ll::mod::NativeMod::current()) {}

// Runs when the launcher loads the mod
bool ClangeMeMod::load() {
    auto &self = getSelf();

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error("No data folder: {}", ec.message());
        return false;
    }
    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("No config folder: {}", ec.message());
        return false;
    }

    // Read the settings file (config.json)
    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load config");
        return false;
    }
    mConfig = mConfigFile->value();

    self.getLogger().info("Reffin's optimiser loaded!");
    return true;
}

// Runs before the game starts. Hooks will go here later
bool ClangeMeMod::enable() {
    if (!mConfig.enabled) {
        getSelf().getLogger().info("Optimiser is turned off in config");
        return true;
    }
    getSelf().getLogger().info("Reffin's optimiser enabled");
    return true;
}

// Runs when the game closes. Undo hooks here
bool ClangeMeMod::disable() {
    return true;
}

// Final cleanup
bool ClangeMeMod::unload() {
    mConfigFile.reset();
    return true;
}

} // namespace clange_me
