#include <cstdlib>

#include <raylib-cpp.hpp>
#include <tmxlite/Map.hpp>

#include "tile_map.hpp"
#include "tile_map_manager.hpp"

auto TileMapManager::get_map(const std::string& path) -> TileMap& {
  if (tmaps_.contains(path)) return tmaps_.at(path);

  tmx::Map tmap;
  if (!tmap.load(path)) {
    ::TraceLog(::LOG_ERROR, "Loading map failed!");
    std::exit(EXIT_FAILURE);
  }

  return tmaps_.emplace(path, TileMap(this, std::move(tmap)))
      .first->second;
}

auto TileMapManager::get_texture(const std::string& path)
    -> raylib::Texture& {
  if (textures_.contains(path)) return textures_.at(path);

  raylib::Texture2D texture(path);
  return textures_.emplace(path, std::move(texture)).first->second;
}
