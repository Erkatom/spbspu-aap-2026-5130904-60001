#include "rectangle.hpp"
#include <stdexcept>

ignashev::Rectangle::Rectangle(double width, double height, const point_t& pos):
  rect_{width, height, pos}
{
  if ((width <= 0.0) || (height <= 0.0))
  {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

ignashev::Rectangle::Rectangle(const rectangle_t& rect):
  Rectangle(rect.width, rect.height, rect.pos)
{}

double ignashev::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

ignashev::rectangle_t ignashev::Rectangle::getFrameRect() const
{
  return rect_;
}

void ignashev::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void ignashev::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void ignashev::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}

ignashev::Shape* ignashev::Rectangle::clone() const
{
  return new Rectangle(*this);
}
