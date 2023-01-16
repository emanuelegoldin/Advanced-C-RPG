#define CATCH_CONFIG_MAIN

#include <string>
#include <string_view>

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include <catch2/catch_test_macros.hpp>

#include "SfmlEventGenerator.h"

#include <GameConfig.h>
#include <MainMenuState.h>
#include <ResourcePath.h>
#include <State.h>

TEST_CASE("MainMenuState: Pause/Resume game", "[MainMenuState]") {
    sf::RenderWindow dummy{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    const StateConfig state_config{ .window = dummy, .config = config, .loader = loader };
//    const config::Config audioConfig(config.audioConfig());
    MusicService musicService(config.audioConfig("music"));
    SfxService sfxService(config.audioConfig("sfx"));
    AudioServices soundServices{musicService, sfxService};
    MainMenuState state(state_config, soundServices);

    REQUIRE_FALSE(state.paused());

    state.pause();
    REQUIRE(state.paused());

    state.pause();
    REQUIRE(state.paused());

    state.resume();
    REQUIRE_FALSE(state.paused());

    state.resume();
    REQUIRE_FALSE(state.paused());
}
