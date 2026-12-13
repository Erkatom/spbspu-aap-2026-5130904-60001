#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

ignashev::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  if (getArea() <= 0.0)
  {
    throw std::invalid_argument("Invalid triangle vertices");
  }
}

double ignashev::Triangle::getArea() const
{
  const double half = 0.5;
  const double cross = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  return half * std::abs(cross);
}

ignashev::rectangle_t ignashev::Triangle::getFrameRect() const
{
  const double half = 0.5;
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t pos{min_x + width * half, min_y + height * half};
  return rectangle_t{width, height, pos};
}

void ignashev::Triangle::move(const point_t& pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void ignashev::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void ignashev::Triangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getCenter();
  a_.x = center.x + (a_.x - center.x) * factor;
  a_.y = center.y + (a_.y - center.y) * factor;
  b_.x = center.x + (b_.x - center.x) * factor;
  b_.y = center.y + (b_.y - center.y) * factor;
  c_.x = center.x + (c_.x - center.x) * factor;
  c_.y = center.y + (c_.y - center.y) * factor;
}

ignashev::Shape* ignashev::Triangle::clone() const
{
  return new Triangle(*this);
}

ignashev::point_t ignashev::Triangle::getCenter() const
{
  const double vertices_count = 3.0;
  return point_t{(a_.x + b_.x + c_.x) / vertices_count, (a_.y + b_.y + c_.y) / vertices_count};
}
