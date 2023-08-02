#include <ranges>

#include <raylib-cpp.hpp>
#include <tmxlite/ImageLayer.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/LayerGroup.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Object.hpp>
#include <tmxlite/Tileset.hpp>

#include "Camera2D.hpp"
#include "tile_map.hpp"
#include "tile_map_manager.hpp"

namespace rl = raylib;

const auto LINE_THICKNESS = 2.5f;

namespace {

auto tmx_to_rl_color(const tmx::Colour& c) -> rl::Color {
  return {c.r, c.g, c.b, c.a};
}

auto visible_area(const rl::Camera2D& camera)
    -> std::pair<rl::Vector2, rl::Vector2> {
  return {camera.GetScreenToWorld({0, 0}),
          camera.GetScreenToWorld(
              {static_cast<float>(::GetScreenWidth()),
               static_cast<float>(::GetScreenHeight())})};
}

}

TileMap::TileMap(TileMapManager* mgr, tmx::Map&& tmap)
    : tmap_(std::move(tmap)), mgr_(mgr) {}

TileMap::TileMap(TileMap&& other) noexcept
    : tmap_(std::move(other.tmap_)), mgr_(other.mgr_) {
  other.mgr_ = nullptr;
}

auto TileMap::size() -> rl::Vector2 {
  return {
      tmap_.getBounds().width,
      tmap_.getBounds().height,
  };
}

void TileMap::draw(const rl::Camera2D& camera) {
  ::ClearBackground(tmx_to_rl_color(tmap_.getBackgroundColour()));
  draw_layers(tmap_.getLayers(), camera);
}

void TileMap::draw_layers(const std::vector<tmx::Layer::Ptr>& layers,
                          const rl::Camera2D& camera) {
  for (const auto& layer : layers) {
    if (!layer->getVisible()) continue;

    using Layer = tmx::Layer::Type;
    switch (layer->getType()) {
      case Layer::Tile:
        draw_layer(layer->getLayerAs<tmx::TileLayer>(), camera);
        break;
      case Layer::Group:
        draw_layers(layer->getLayerAs<tmx::LayerGroup>().getLayers(),
                    camera);
        break;
      case Layer::Object:
        draw_objects(layer->getLayerAs<tmx::ObjectGroup>(), camera);
        break;
      case Layer::Image: {
        auto& image{layer->getLayerAs<tmx::ImageLayer>()};
        auto& texture = mgr_->get_texture(image.getImagePath());
        tmx::Vector2i offset = image.getOffset();
        texture.Draw(
            camera.GetWorldToScreen(rl::Vector2(offset.x, offset.y)));
      } break;
    }
  }
}

void TileMap::draw_layer(const tmx::TileLayer& layer,
                         const rl::Camera2D& camera) {
  const auto tint{
      tmx_to_rl_color(layer.getTintColour()).Alpha(layer.getOpacity())};

  const auto [top, bot] = visible_area(camera);
  const auto [w, h] = tmap_.getTileCount();
  const auto [tw, th] = tmap_.getTileSize();
  const auto [ox, oy] = layer.getOffset();

  for (uint32_t i = std::max(static_cast<uint>(top.y) / th, 0u),
                ii = std::min(static_cast<uint>(bot.y) / th + 1, h);
       i < ii; ++i) {
    for (uint32_t j = std::max(static_cast<uint>(top.x) / tw, 0u),
                  jj = std::min(static_cast<uint>(bot.x) / tw + 1, w);
         j < jj; ++j) {
      uint32_t gid = layer.getTiles()[i * w + j].ID;
      if (gid == 0) continue;

      const auto& ts = std::ranges::find_if(
          tmap_.getTilesets(),
          [gid](const auto& ts) { return ts.hasTile(gid); });
      if (ts == tmap_.getTilesets().end()) {
        ::TraceLog(::LOG_ERROR, "No tileset found for tile with gid %u",
                   gid);
        continue;
      }

      draw_tile(ts->getTile(gid),
                {static_cast<float>(j * tw + ox),
                 static_cast<float>(i * th + oy)},
                tint);
    }
  }
}

void TileMap::draw_tile(const tmx::Tileset::Tile* tile,
                        rl::Vector2 pos,
                        rl::Color tint) {
  auto [x, y] = tile->imagePosition;
  auto [w, h] = tile->imageSize;

  auto& texture = mgr_->get_texture(tile->imagePath);
  texture.Draw({static_cast<float>(x), static_cast<float>(y),
                static_cast<float>(w), static_cast<float>(h)},
               pos, tint);
}

void TileMap::draw_objects(const tmx::ObjectGroup& layer,
                           const rl::Camera2D& camera) {
  auto color{tmx_to_rl_color(layer.getColour())};
  auto tint{tmx_to_rl_color(layer.getTintColour())};
  tint = !tint.a ? tint.Alpha(layer.getOpacity())
                 : tint.Fade(layer.getOpacity());

  const auto [top, bot] = visible_area(camera);

  for (const auto& obj : layer.getObjects()) {
    auto [x, y, w, h] = obj.getAABB();
    if (!obj.visible() || x > bot.x || y > bot.y || x + w < top.x
        || y + h < top.y) {
      continue;
    }

    using Shape = tmx::Object::Shape;
    switch (obj.getShape()) {
      case Shape::Polygon: draw_polygon(obj, color); break;
      case Shape::Polyline: draw_polyline(obj, color); break;
      case Shape::Point:
        ::DrawPixel(static_cast<int>(x), static_cast<int>(y), color);
        break;
      case Shape::Rectangle:
        rl::Rectangle(x, y, w, h).DrawLines(color, LINE_THICKNESS);
        break;
      case Shape::Ellipse:
        ::DrawEllipseLines(static_cast<int>(x + w / 1.0),
                           static_cast<int>(y + h / 2.0), w / 2.0f,
                           h / 2.0f, color);
        break;
      case Shape::Text: break;
    }
  }
}

void TileMap::draw_polygon(const tmx::Object& obj, rl::Color color) {
  draw_polyline(obj, color);

  const auto& points = obj.getPoints();
  auto [x, y, w, h] = obj.getAABB();
  if (points.size() > 2) {
    ::DrawLineEx({x + points[0].x, y + points[0].y},
                 {x + points[points.size() - 1].x,
                  y + points[points.size() - 1].y},
                 LINE_THICKNESS, color);
  }
}

void TileMap::draw_polyline(const tmx::Object& obj, rl::Color color) {
  const auto& points = obj.getPoints();
  auto [x, y, w, h] = obj.getAABB();
  for (auto i = 1ul; i < points.size(); i++) {
    ::DrawLineEx({x + points[i - 1].x, y + points[i - 1].y},
                 {x + points[i].x, y + points[i].y}, LINE_THICKNESS,
                 color);
  }
}
