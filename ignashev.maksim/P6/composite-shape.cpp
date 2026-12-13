#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

ignashev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  count_(0)
{}

ignashev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  count_(0)
{
  if (other.count_ == 0)
  {
    return;
  }
  shapes_ = new Shape*[other.count_];
  for (size_t i = 0; i < other.count_; ++i)
  {
    try
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++count_;
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
}

ignashev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  count_(other.count_)
{
  other.shapes_ = nullptr;
  other.count_ = 0;
}

ignashev::CompositeShape::~CompositeShape()
{
  clear();
}

ignashev::CompositeShape& ignashev::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

ignashev::CompositeShape& ignashev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void ignashev::CompositeShape::append(const Shape& shape)
{
  add(count_, shape);
}

void ignashev::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void ignashev::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > count_)
  {
    throw std::out_of_range("Index out of range");
  }
  Shape** new_shapes = new Shape*[count_ + 1];
  Shape* copy = nullptr;
  try
  {
    copy = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = copy;
  for (size_t i = index; i < count_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++count_;
}

ignashev::Shape& ignashev::CompositeShape::first()
{
  return *shapes_[0];
}

const ignashev::Shape& ignashev::CompositeShape::first() const
{
  return *shapes_[0];
}

ignashev::Shape& ignashev::CompositeShape::last()
{
  return *shapes_[count_ - 1];
}

const ignashev::Shape& ignashev::CompositeShape::last() const
{
  return *shapes_[count_ - 1];
}

ignashev::Shape& ignashev::CompositeShape::at(size_t index)
{
  if (index >= count_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

const ignashev::Shape& ignashev::CompositeShape::at(size_t index) const
{
  if (index >= count_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

ignashev::Shape& ignashev::CompositeShape::get(size_t index)
{
  return *shapes_[index];
}

const ignashev::Shape& ignashev::CompositeShape::get(size_t index) const
{
  return *shapes_[index];
}

void ignashev::CompositeShape::remove(size_t index)
{
  if (index >= count_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (count_ == 1)
  {
    clear();
    return;
  }
  Shape** new_shapes = new Shape*[count_ - 1];
  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (size_t i = index + 1; i < count_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --count_;
}

void ignashev::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(0);
}

void ignashev::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(count_ - 1);
}

void ignashev::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < count_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  count_ = 0;
}

size_t ignashev::CompositeShape::size() const noexcept
{
  return count_;
}

bool ignashev::CompositeShape::empty() const noexcept
{
  return count_ == 0;
}

double ignashev::CompositeShape::getArea() const
{
  double total = 0.0;
  for (size_t i = 0; i < count_; ++i)
  {
    total += shapes_[i]->getArea();
  }
  return total;
}

ignashev::rectangle_t ignashev::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
  }
  const double half = 0.5;
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width * half;
  double max_x = first_rect.pos.x + first_rect.width * half;
  double min_y = first_rect.pos.y - first_rect.height * half;
  double max_y = first_rect.pos.y + first_rect.height * half;

  for (size_t i = 1; i < count_; ++i)
  {
    const rectangle_t current = shapes_[i]->getFrameRect();
    min_x = std::min(min_x, current.pos.x - current.width * half);
    max_x = std::max(max_x, current.pos.x + current.width * half);
    min_y = std::min(min_y, current.pos.y - current.height * half);
    max_y = std::max(max_y, current.pos.y + current.height * half);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t pos{min_x + width * half, min_y + height * half};
  return rectangle_t{width, height, pos};
}

void ignashev::CompositeShape::move(const point_t& pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void ignashev::CompositeShape::move(double dx, double dy)
{
  for (size_t i = 0; i < count_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void ignashev::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getFrameRect().pos;
  for (size_t i = 0; i < count_; ++i)
  {
    const rectangle_t before = shapes_[i]->getFrameRect();
    shapes_[i]->move(center);
    const rectangle_t at_center = shapes_[i]->getFrameRect();
    shapes_[i]->scale(factor);
    const double dx = (before.pos.x - at_center.pos.x) * factor;
    const double dy = (before.pos.y - at_center.pos.y) * factor;
    shapes_[i]->move(dx, dy);
  }
}

void ignashev::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(count_, other.count_);
}
