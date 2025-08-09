#include <cstdlib>   // exit
#include <memory>    // make_unique, unique_ptr
#include <string>    // to_string

#include <absl/flags/flag.h>
#include <absl/flags/parse.h>
#include <raylib-cpp.hpp>
#include <sol/sol.hpp>

#include "game_data.hpp"
#include "game_state.hpp"
#include "state_manager.hpp"
#include "tile_map_manager.hpp"

namespace rl = raylib;

struct Config final {
  int width;
  int height;
  int fps;
  bool vsync;

  static const int DEFAULT_WIDTH = 960;
  static const int DEFAULT_HEIGHT = 720;
  static const int DEFAULT_FPS = 0;
};

ABSL_FLAG(uint16_t, fps, Config::DEFAULT_FPS, "Cap the frame rate");
ABSL_FLAG(uint16_t,
          width,
          Config::DEFAULT_WIDTH,
          "Width of the window");
ABSL_FLAG(uint16_t,
          height,
          Config::DEFAULT_HEIGHT,
          "Height of the window");
ABSL_FLAG(bool, vsync, true, "Enable vsync");

void show_fps(rl::Window& window) {
  const auto fps_text{std::to_string(window.GetFPS())};
  const auto fps_text_size = 16;
  rl::DrawText(
      fps_text,
      window.GetWidth() - rl::MeasureText(fps_text, fps_text_size), 0,
      fps_text_size, rl::MAGENTA);
}

auto main(int argc, char** argv) -> int {
  absl::ParseCommandLine(argc, argv);
  Config config{
      .width = absl::GetFlag(FLAGS_width),
      .height = absl::GetFlag(FLAGS_height),
      .fps = absl::GetFlag(FLAGS_fps),
      .vsync = absl::GetFlag(FLAGS_vsync),
  };

  rl::Window window{};
  window.SetState(FLAG_VSYNC_HINT);

  window.Init(config.width, config.height, "borealis");
  window.SetTargetFPS(config.fps);

  StateManager<GameData> sm{};
  TileMapManager tm{};
  sm.push(std::make_unique<GameState>(window,
                                      tm.get_map("res/island.tmx")));

  while (!window.ShouldClose() && !sm.empty()) {
    sm.update({sm, tm, window});

    window.BeginDrawing().ClearBackground(rl::BLACK);
    sm.draw();
#ifdef DEBUG
    show_fps(window);
#endif
    window.EndDrawing();
  }

  return 0;
}
