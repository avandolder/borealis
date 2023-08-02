#ifndef TILE_MAP_HPP
#define TILE_MAP_HPP

#include <memory>
#include <string>

#include <raylib-cpp.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Object.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/Tileset.hpp>

struct TileMapManager;

struct TileMap final {
 private:
  tmx::Map tmap_;
  TileMapManager* mgr_;

  void draw_layers(const std::vector<tmx::Layer::Ptr>& layers,
                   const raylib::Camera2D& camera);
  void draw_layer(const tmx::TileLayer& layer,
                  const raylib::Camera2D& camera);
  void draw_tile(const tmx::Tileset::Tile* tile,
                 raylib::Vector2 pos,
                 raylib::Color tint);
  void draw_objects(const tmx::ObjectGroup& layer,
                    const raylib::Camera2D& camera);
  void draw_polyline(const tmx::Object& obj, raylib::Color color);
  void draw_polygon(const tmx::Object& obj, raylib::Color color);

 public:
  explicit TileMap(TileMapManager*, tmx::Map&&);
  ~TileMap() = default;

  TileMap(TileMap&&) noexcept;
  auto operator=(TileMap&&) -> TileMap& = default;

  TileMap(TileMap&) = delete;
  void operator=(TileMap&) = delete;

  void draw(const raylib::Camera2D& camera);

  // Size in integer pixels.
  auto size() -> raylib::Vector2;
};

#endif /* TILE_MAP_HPP */
