#ifndef TILE_MAP_MANAGER_HPP
#define TILE_MAP_MANAGER_HPP

#include <string>
#include <unordered_map>

#include <raylib-cpp.hpp>

struct TileMap;

struct TileMapManager final {
 private:
  std::unordered_map<std::string, TileMap> tmaps_;
  std::unordered_map<std::string, raylib::Texture> textures_;

 public:
  TileMapManager() = default;
  ~TileMapManager() = default;

  TileMapManager(const TileMapManager&) = delete;
  TileMapManager(TileMapManager&&) = delete;
  void operator=(const TileMapManager&) = delete;
  auto operator=(TileMapManager&&) -> TileMapManager& = delete;

  auto get_map(const std::string&) -> TileMap&;
  auto get_texture(const std::string&) -> raylib::Texture&;
};

#endif /* TILE_MAP_MANAGER_HPP */
