#include "polygon.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

ignashev::Polygon::Polygon(const point_t* vertices, size_t count):
  vertices_(nullptr),
  count_(count)
{
  const size_t min_vertices = 3;
  if ((vertices == nullptr) || (count < min_vertices))
  {
    throw std::invalid_argument("Invalid polygon vertices count");
  }
  vertices_ = new point_t[count_];
  for (size_t i = 0; i < count_; ++i)
  {
    vertices_[i] = vertices[i];
  }
  if (getArea() <= 0.0)
  {
    delete[] vertices_;
    throw std::invalid_argument("Degenerate polygon");
  }
}

ignashev::Polygon::Polygon(const Polygon& other):
  vertices_(new point_t[other.count_]),
  count_(other.count_)
{
  for (size_t i = 0; i < count_; ++i)
  {
    vertices_[i] = other.vertices_[i];
  }
}

ignashev::Polygon::Polygon(Polygon&& other) noexcept:
  vertices_(other.vertices_),
  count_(other.count_)
{
  other.vertices_ = nullptr;
  other.count_ = 0;
}

ignashev::Polygon::~Polygon()
{
  delete[] vertices_;
}

ignashev::Polygon& ignashev::Polygon::operator=(const Polygon& other)
{
  if (this != &other)
  {
    Polygon temp(other);
    std::swap(vertices_, temp.vertices_);
    std::swap(count_, temp.count_);
  }
  return *this;
}

ignashev::Polygon& ignashev::Polygon::operator=(Polygon&& other) noexcept
{
  if (this != &other)
  {
    delete[] vertices_;
    vertices_ = other.vertices_;
    count_ = other.count_;
    other.vertices_ = nullptr;
    other.count_ = 0;
  }
  return *this;
}

double ignashev::Polygon::getArea() const
{
  const double half = 0.5;
  double double_area = 0.0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t next = (i + 1) % count_;
    double_area += vertices_[i].x * vertices_[next].y - vertices_[next].x * vertices_[i].y;
  }
  return half * std::abs(double_area);
}

ignashev::rectangle_t ignashev::Polygon::getFrameRect() const
{
  const double half = 0.5;
  double min_x = vertices_[0].x;
  double max_x = vertices_[0].x;
  double min_y = vertices_[0].y;
  double max_y = vertices_[0].y;

  for (size_t i = 1; i < count_; ++i)
  {
    if (vertices_[i].x < min_x)
    {
      min_x = vertices_[i].x;
    }
    if (vertices_[i].x > max_x)
    {
      max_x = vertices_[i].x;
    }
    if (vertices_[i].y < min_y)
    {
      min_y = vertices_[i].y;
    }
    if (vertices_[i].y > max_y)
    {
      max_y = vertices_[i].y;
    }
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t pos{min_x + width * half, min_y + height * half};
  return rectangle_t{width, height, pos};
}

void ignashev::Polygon::move(const point_t& pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void ignashev::Polygon::move(double dx, double dy)
{
  for (size_t i = 0; i < count_; ++i)
  {
    vertices_[i].x += dx;
    vertices_[i].y += dy;
  }
}

void ignashev::Polygon::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getCenter();
  for (size_t i = 0; i < count_; ++i)
  {
    vertices_[i].x = center.x + (vertices_[i].x - center.x) * factor;
    vertices_[i].y = center.y + (vertices_[i].y - center.y) * factor;
  }
}

ignashev::Shape* ignashev::Polygon::clone() const
{
  return new Polygon(*this);
}

ignashev::point_t ignashev::Polygon::getCenter() const
{
  double sum_x = 0.0;
  double sum_y = 0.0;
  for (size_t i = 0; i < count_; ++i)
  {
    sum_x += vertices_[i].x;
    sum_y += vertices_[i].y;
  }
  const double divisor = static_cast< double >(count_);
  return point_t{sum_x / divisor, sum_y / divisor};
}
